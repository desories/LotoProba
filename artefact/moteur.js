// Moteur de LotoProba : mêmes règles que app/loto.py.
const Loto = {
  JOURS: [1, 3, 6],                       // lundi, mercredi, samedi
  CHANCES_PEU_JOUEES: [1, 2, 10],

  lireCsv(texte) {                        // du plus récent au plus ancien
    return texte.trim().split(/\r?\n/).map(l => {
      const c = l.split(";");
      return {date: c[0], boules: c.slice(1, 6).map(Number), chance: +c[6]};
    });
  },

  // Date et heure de Paris, quel que soit le fuseau de l'appareil.
  paris(t = new Date()) {
    const p = {};
    for (const x of new Intl.DateTimeFormat("en-CA", {timeZone: "Europe/Paris", hourCycle: "h23",
      year: "numeric", month: "2-digit", day: "2-digit", hour: "2-digit", minute: "2-digit"}).formatToParts(t)) p[x.type] = x.value;
    return {jour: `${p.year}-${p.month}-${p.day}`, minutes: p.hour * 60 + +p.minute};
  },
  decaler(jour, n) {
    const d = new Date(jour + "T12:00Z");
    d.setUTCDate(d.getUTCDate() + n);
    return d.toISOString().slice(0, 10);
  },
  tirageLe(jour) { return this.JOURS.includes(new Date(jour + "T12:00Z").getUTCDay()); },
  prochain(t) {
    const p = this.paris(t);
    let j = p.minutes >= 20 * 60 ? this.decaler(p.jour, 1) : p.jour;
    while (!this.tirageLe(j)) j = this.decaler(j, 1);
    return j;
  },
  attendu(t) {
    const p = this.paris(t);
    let j = p.minutes < 21 * 60 + 30 ? this.decaler(p.jour, -1) : p.jour;
    while (!this.tirageLe(j)) j = this.decaler(j, -1);
    return j;
  },

  compteur(taille) {
    const zeros = () => Array(taille + 1).fill(0);
    const c = {taille, total: 0, sorties: zeros(), ecart: zeros(), max: zeros(), recents: []};
    c.ajouter = nums => {
      c.total += nums.length;
      for (let n = 1; n <= taille; n++) {
        if (nums.includes(n)) { c.sorties[n]++; c.ecart[n] = 0; }
        else c.max[n] = Math.max(c.max[n], ++c.ecart[n]);
      }
      c.recents = [...c.recents, nums].slice(-10);
    };
    c.forme = n => c.recents.filter(t => t.includes(n)).length;
    c.note = n => {
      const d = c.sorties[n] - c.total / taille;
      return (d > 0 ? Math.cbrt(d) : Math.sqrt(-d)) + Math.sqrt(c.forme(n))
        + 1.5 * Math.sqrt(c.max[n] / taille) - Math.cbrt(c.ecart[n] || c.max[n]);
    };
    return c;
  },
  compter(tirages) {
    const boules = this.compteur(49), chance = this.compteur(10);
    for (const t of [...tirages].reverse()) { boules.ajouter(t.boules); chance.ajouter([t.chance]); }
    return {boules, chance};
  },
  meilleurs(cle, taille) {
    return Array.from({length: taille}, (_, i) => [i + 1, cle(i + 1)])
      .sort((a, b) => b[1] - a[1] || a[0] - b[0]).map(x => x[0]);
  },

  bilan(tirages, amorce = 200) {          // chaque méthode ne voit que le passé
    const c = this.compteur(49), joues = tirages.length - amorce;
    const m = [["Notation", c.note], ["Les plus sortis", n => c.sorties[n]], ["Les plus en retard", n => c.ecart[n]]];
    const bons = m.map(() => 0);
    [...tirages].reverse().forEach((t, i) => {
      if (i >= amorce) m.forEach(([, cle], k) => {
        bons[k] += this.meilleurs(cle, 49).slice(0, 5).filter(n => t.boules.includes(n)).length;
      });
      c.ajouter(t.boules);
    });
    return {joues, hasard: 25 / 49, marge: 1.96 * Math.sqrt(5 * 5 / 49 * 44 / 49 * 44 / 48 / joues),
      methodes: m.map(([nom], k) => ({nom, moyenne: bons[k] / joues}))};
  },

  popularite(boules, dejaSorties = new Set()) {
    const b = [...boules].sort((x, y) => x - y);
    let p = 2 * Math.max(0, b.filter(n => n <= 31).length - 2) + 2 * Math.max(0, b.filter(n => n <= 12).length - 1);
    for (let i = 2; i < 5; i++) if (b[i] - b[i - 1] === b[i - 1] - b[i - 2]) p += 3;
    const diz = b.map(n => Math.floor(n / 10));
    p += 2 * Math.max(0, Math.max(...diz.map(d => diz.filter(x => x === d).length)) - 2);
    return p + (dejaSorties.has(b.join()) ? 5 : 0);
  },

  hasard(n) {                             // entier uniforme de 0 à n-1
    const a = new Uint32Array(1), lim = 2 ** 32 - 2 ** 32 % n;
    do crypto.getRandomValues(a); while (a[0] >= lim);
    return a[0] % n;
  },
  echantillon(liste, k) {
    const l = [...liste];
    return Array.from({length: k}, () => l.splice(this.hasard(l.length), 1)[0]);
  },

  proposer(tirages, methode, combien, fixes, chance) {
    const manque = 5 - fixes.length;
    let libres = Array.from({length: 49}, (_, i) => i + 1).filter(n => !fixes.includes(n));
    let chances = Array.from({length: 10}, (_, i) => i + 1);
    if (methode === "notation") {
      const c = this.compter(tirages);
      libres = this.meilleurs(c.boules.note, 49).filter(n => !fixes.includes(n)).slice(0, 15);
      chances = this.meilleurs(c.chance.note, 10).slice(0, 3);
    } else if (methode === "discrete") chances = this.CHANCES_PEU_JOUEES;
    const passees = new Set(tirages.map(t => t.boules.join())), grilles = [];
    for (let essai = 0; essai < 200 && grilles.length < combien; essai++) {
      let tirees = this.echantillon(libres, manque), ch = chances[this.hasard(chances.length)];
      if (methode === "notation" && !essai) { tirees = libres.slice(0, manque); ch = chances[0]; }
      if (methode === "discrete") {
        let mieux = this.popularite([...fixes, ...tirees], passees);
        for (let i = 0; i < 99; i++) {
          const s = this.echantillon(libres, manque), p = this.popularite([...fixes, ...s], passees);
          if (p < mieux) { mieux = p; tirees = s; }
        }
      }
      const g = {boules: [...fixes, ...tirees].sort((a, b) => a - b), chance: chance || ch};
      if (!grilles.some(x => x.chance === g.chance && x.boules.join() === g.boules.join())) grilles.push(g);
    }
    return grilles;
  },
};
if (typeof module !== "undefined") module.exports = Loto;
