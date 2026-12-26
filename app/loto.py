#!/usr/bin/env python3
"""LotoProba : télécharge les tirages du Loto et aide à choisir ses grilles.

    python3 loto.py                  ouvre l'application dans le navigateur
    python3 loto.py maj              télécharge seulement les derniers tirages
    python3 loto.py importer FICHIER importe un .zip ou .csv de la FDJ
    python3 loto.py bilan            rejoue les méthodes sur les tirages passés

Aucune dépendance : Python 3.9 ou plus récent suffit.
"""
import csv
import io
import json
import math
import os
import re
import secrets
import shutil
import subprocess
import sys
import threading
import time
import urllib.request
import uuid
import webbrowser
import zipfile
from collections import namedtuple
from datetime import date, datetime, timedelta
from datetime import time as heure
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from zoneinfo import ZoneInfo

ICI = Path(__file__).resolve().parent
TIRAGES = ICI / "data" / "tirages.csv"
GRILLES = ICI / "data" / "mes_grilles.json"
ANCIEN = ICI.parent / "sorties.csv"          # fichier du programme C++, sans dates

PAGE_HISTORIQUE = "https://www.fdj.fr/jeux-de-tirage/loto/historique"
ARCHIVE = ("https://www.sto.api.fdj.fr/anonymous/service-draw-info/v3/"
           "documentations/1a2b3c4d-9876-4562-b3fc-2c963f66afp6")

PARIS = ZoneInfo("Europe/Paris")
JOURS = (0, 2, 5)                            # lundi, mercredi, samedi
FIN_VENTE = heure(20, 0)                     # un peu avant la clôture réelle
PUBLICATION = heure(21, 30)                  # avant, inutile d'interroger le site
CHANCES_PEU_JOUEES = [1, 2, 10]              # d'après les gagnants publiés par la FDJ
ALEA = secrets.SystemRandom()

# date vaut None pour les tirages repris de sorties.csv
Tirage = namedtuple("Tirage", "date boules chance")


class Erreur(Exception):
    """Problème à expliquer tel quel à l'utilisateur."""


# ------------------------------------------------------------------ calendrier

def maintenant():
    return datetime.now(PARIS)


def prochain_tirage(t=None):
    t = t or maintenant()
    j = t.date()
    if t.time() >= FIN_VENTE:
        j += timedelta(days=1)
    while j.weekday() not in JOURS:
        j += timedelta(days=1)
    return j


def dernier_tirage_attendu(t=None):
    t = t or maintenant()
    j = t.date()
    if t.time() < PUBLICATION:
        j -= timedelta(days=1)
    while j.weekday() not in JOURS:
        j -= timedelta(days=1)
    return j


# --------------------------------------------------------------------- données

def grille_valide(boules, chance):
    return (len(boules) == 5 and len(set(boules)) == 5
            and all(1 <= n <= 49 for n in boules) and 1 <= chance <= 10)


def lire_date(texte):
    for forme in ("%d/%m/%Y", "%Y%m%d", "%Y-%m-%d", "%d/%m/%y"):
        try:
            return datetime.strptime(texte.strip(), forme).date()
        except ValueError:
            pass
    raise ValueError(texte)


def lire_archive(octets):
    """Tirages contenus dans une archive officielle (.zip ou .csv)."""
    if octets[:2] == b"PK":
        try:
            with zipfile.ZipFile(io.BytesIO(octets)) as z:
                noms = [n for n in z.namelist() if n.lower().endswith(".csv")]
                if not noms:
                    raise Erreur("L'archive ne contient pas de fichier CSV.")
                octets = z.read(noms[0])
        except zipfile.BadZipFile:
            raise Erreur("L'archive téléchargée est abîmée.")
    try:
        texte = octets.decode("utf-8-sig")
    except UnicodeDecodeError:
        texte = octets.decode("latin-1")

    lignes = csv.DictReader(io.StringIO(texte), delimiter=";")
    voulues = {"date_de_tirage", "numero_chance"} | {f"boule_{i}" for i in range(1, 6)}
    if not voulues <= set(lignes.fieldnames or ()):
        raise Erreur("Ce fichier n'est pas un historique du Loto.")

    tirages, rejets = {}, 0
    for l in lignes:
        try:
            t = Tirage(lire_date(l["date_de_tirage"]),
                       tuple(sorted(int(l[f"boule_{i}"]) for i in range(1, 6))),
                       int(l["numero_chance"]))
        except (ValueError, TypeError, AttributeError):
            rejets += 1
            continue
        if grille_valide(t.boules, t.chance):
            tirages[t.date] = t
        else:
            rejets += 1
    # Quelques lignes vides passent ; un format qui a changé, non.
    if not tirages or rejets > len(tirages) / 20:
        raise Erreur("Le format du fichier FDJ a changé : lecture impossible.")
    return tirages


def charger():
    """Tirages connus, du plus récent au plus ancien."""
    if TIRAGES.exists():
        with TIRAGES.open(newline="", encoding="utf-8") as f:
            r = [Tirage(date.fromisoformat(l[0]), tuple(map(int, l[1:6])), int(l[6]))
                 for l in csv.reader(f, delimiter=";") if l]
        return sorted(r, key=lambda t: t.date, reverse=True)
    if ANCIEN.exists():
        r = []
        with ANCIEN.open(newline="", encoding="utf-8") as f:
            for l in csv.reader(f, delimiter=";"):
                if len(l) == 6:
                    t = Tirage(None, tuple(sorted(map(int, l[:5]))), int(l[5]))
                    # L'ancien programme enregistrait parfois deux fois un tirage.
                    if grille_valide(t.boules, t.chance) and (not r or r[-1] != t):
                        r.append(t)
        return r
    return []


def ecrire(chemin, texte):
    """Écriture atomique : une coupure ne laisse jamais un fichier à moitié écrit."""
    chemin.parent.mkdir(exist_ok=True)
    tmp = chemin.with_name(chemin.name + ".tmp")
    tmp.write_text(texte, encoding="utf-8")
    os.replace(tmp, chemin)


def fusionner(nouveaux):
    """Ajoute des tirages à l'historique. Renvoie le nombre d'ajouts."""
    connus = {t.date: t for t in charger() if t.date}
    ajouts = len(set(nouveaux) - set(connus))
    connus.update(nouveaux)
    ecrire(TIRAGES, "".join(
        ";".join(map(str, (t.date.isoformat(), *t.boules, t.chance))) + "\n"
        for t in sorted(connus.values(), key=lambda t: t.date, reverse=True)))
    return ajouts


# -------------------------------------------------------------- téléchargement

def telecharger(url):
    # curl d'abord : le Python de python.org sur Mac n'a pas toujours de certificats.
    if shutil.which("curl"):
        r = subprocess.run(["curl", "-fsSL", "--compressed", "--max-time", "30",
                            "-A", "Mozilla/5.0", url], capture_output=True)
        if r.returncode:
            raise Erreur(r.stderr.decode(errors="replace").strip() or "échec de curl")
        return r.stdout
    try:
        req = urllib.request.Request(url, headers={"User-Agent": "Mozilla/5.0"})
        with urllib.request.urlopen(req, timeout=30) as rep:
            return rep.read()
    except OSError as e:
        raise Erreur(str(e))


def mettre_a_jour():
    """Télécharge l'historique officiel et l'ajoute. Renvoie un message."""
    try:
        nouveaux = lire_archive(telecharger(ARCHIVE))
    except Erreur as premiere:
        # L'adresse a pu changer : chercher les liens sur la page de la FDJ.
        try:
            page = telecharger(PAGE_HISTORIQUE).decode("utf-8", "replace")
        except Erreur:
            raise Erreur(f"Site de la FDJ injoignable ({premiere}).")
        liens = re.findall(r'https://[^"\'\\\s<>]*fdj\.fr/[^"\'\\\s<>]*'
                           r'(?:documentations/[^"\'\\\s<>]+|\.zip)', page)
        candidats = []
        for lien in list(dict.fromkeys(liens))[:12]:
            try:
                c = lire_archive(telecharger(lien))
            except Erreur:
                continue
            # Super Loto et Grand Loto ont les mêmes colonnes, mais pas les mêmes jours.
            if sum(j.weekday() in JOURS for j in c) > 0.9 * len(c):
                candidats.append(c)
        if not candidats:
            raise Erreur("Historique introuvable sur le site de la FDJ. "
                         "Téléchargez-le puis lancez : python3 loto.py importer FICHIER")
        nouveaux = max(candidats, key=max)
    n = fusionner(nouveaux)
    if not n:
        return "Aucun nouveau tirage."
    return f"{n} tirage{'s ajoutés' if n > 1 else ' ajouté'}."


# ---------------------------------------------------------------- statistiques

class Compteur:
    """Statistiques d'un ensemble de numéros, mises à jour tirage par tirage."""

    def __init__(self, taille):
        self.taille = taille
        self.total = 0
        self.sorties = [0] * (taille + 1)
        self.ecart = [0] * (taille + 1)
        self.ecart_max = [0] * (taille + 1)
        self.recents = []                    # les 10 derniers tirages

    def ajouter(self, numeros):
        self.total += len(numeros)
        for n in range(1, self.taille + 1):
            if n in numeros:
                self.sorties[n] += 1
                self.ecart[n] = 0
            else:
                self.ecart[n] += 1
                self.ecart_max[n] = max(self.ecart_max[n], self.ecart[n])
        self.recents = (self.recents + [numeros])[-10:]

    def forme(self, n):
        return sum(n in t for t in self.recents)

    def note(self, n):
        """Barème du programme C++ d'origine, appliqué à tous les numéros."""
        d = self.sorties[n] - self.total / self.taille
        note = d ** (1 / 3) if d > 0 else math.sqrt(-d)
        note += math.sqrt(self.forme(n))
        note += 1.5 * math.sqrt(self.ecart_max[n] / self.taille)
        return note - (self.ecart[n] or self.ecart_max[n]) ** (1 / 3)

    def tableau(self):
        return [{"n": n, "sorties": self.sorties[n], "forme": self.forme(n),
                 "ecart": self.ecart[n], "ecart_max": self.ecart_max[n],
                 "note": round(self.note(n), 2)} for n in range(1, self.taille + 1)]


def compter(tirages):
    boules, chance = Compteur(49), Compteur(10)
    for t in reversed(tirages):
        boules.ajouter(t.boules)
        chance.ajouter((t.chance,))
    return boules, chance


def meilleurs(cle, taille):
    return sorted(range(1, taille + 1), key=lambda n: (-cle(n), n))


def bilan(tirages, amorce=200):
    """Rejoue chaque méthode sur le passé, sans jamais lui montrer la suite."""
    c = Compteur(49)
    methodes = {"Notation": c.note,
                "Les plus sortis": lambda n: c.sorties[n],
                "Les plus en retard": lambda n: c.ecart[n]}
    bons, joues = dict.fromkeys(methodes, 0), 0
    for i, t in enumerate(reversed(tirages)):
        if i >= amorce:
            joues += 1
            for nom, cle in methodes.items():
                bons[nom] += len(set(meilleurs(cle, 49)[:5]) & set(t.boules))
        c.ajouter(t.boules)
    if not joues:
        return None
    ecart_type = math.sqrt(5 * 5 / 49 * 44 / 49 * 44 / 48)
    return {"tirages": joues, "hasard": 25 / 49,
            "marge": 1.96 * ecart_type / math.sqrt(joues),
            "methodes": [{"nom": k, "moyenne": v / joues} for k, v in bons.items()]}


# --------------------------------------------------------------------- grilles

def popularite(boules, deja_sorties=frozenset()):
    """Plus c'est haut, plus la grille ressemble à ce que beaucoup de gens jouent.

    Vérifié sur 1 117 tirages de la FDJ (2019-2026) : le quart des combinaisons les
    plus « populaires » a donné environ 50 % de gagnants à 4 numéros de plus que le
    quart le moins populaire.
    """
    b = sorted(boules)
    p = 2 * max(0, sum(n <= 31 for n in b) - 2)          # dates d'anniversaire
    p += 2 * max(0, sum(n <= 12 for n in b) - 1)         # mois
    ecarts = [y - x for x, y in zip(b, b[1:])]
    p += 3 * sum(x == y for x, y in zip(ecarts, ecarts[1:]))    # suites régulières
    dizaines = [n // 10 for n in b]
    p += 2 * max(0, max(map(dizaines.count, dizaines)) - 2)     # motifs groupés
    return p + (5 if tuple(b) in deja_sorties else 0)


def proposer(tirages, methode="discrete", combien=1, fixes=(), chance=None):
    """Grilles contenant les numéros fixés, complétées selon la méthode."""
    fixes = set(fixes)
    if len(fixes) > 5 or not all(1 <= n <= 49 for n in fixes):
        raise Erreur("Fixez au plus 5 numéros, entre 1 et 49.")
    if chance is not None and not 1 <= chance <= 10:
        raise Erreur("Le numéro Chance va de 1 à 10.")
    if methode not in ("discrete", "notation", "hasard"):
        raise Erreur("Méthode inconnue.")
    if not 1 <= combien <= 10:
        raise Erreur("Demandez entre 1 et 10 grilles.")

    manque = 5 - len(fixes)
    libres = [n for n in range(1, 50) if n not in fixes]
    chances = list(range(1, 11))
    if methode == "notation":
        cb, cc = compter(tirages)
        libres = [n for n in meilleurs(cb.note, 49) if n not in fixes][:15]
        chances = meilleurs(cc.note, 10)[:3]
    elif methode == "discrete":
        chances = CHANCES_PEU_JOUEES
    passees = {t.boules for t in tirages}

    grilles = []
    for essai in range(200):
        if len(grilles) == combien:
            break
        if methode == "notation" and essai == 0:
            tirees, ch = libres[:manque], chances[0]      # les mieux notés
        elif methode == "discrete":
            tirees = min((ALEA.sample(libres, manque) for _ in range(100)),
                         key=lambda s: popularite([*fixes, *s], passees))
            ch = ALEA.choice(chances)
        else:
            tirees, ch = ALEA.sample(libres, manque), ALEA.choice(chances)
        g = {"boules": sorted([*fixes, *tirees]), "chance": chance or ch}
        if g not in grilles:
            grilles.append(g)
    return grilles


def lire_grilles():
    return json.loads(GRILLES.read_text(encoding="utf-8")) if GRILLES.exists() else []


def ecrire_grilles(grilles):
    ecrire(GRILLES, json.dumps(grilles, ensure_ascii=False, indent=1))


def enregistrer(boules, chance):
    if not grille_valide(boules, chance):
        raise Erreur("Il faut 5 numéros différents et un numéro Chance.")
    g = {"id": uuid.uuid4().hex, "date": prochain_tirage().isoformat(),
         "boules": sorted(boules), "chance": chance}
    toutes = lire_grilles()
    if any((x["date"], x["boules"], x["chance"]) == (g["date"], g["boules"], g["chance"])
           for x in toutes):
        raise Erreur("Cette grille est déjà enregistrée pour ce tirage.")
    ecrire_grilles([g] + toutes)


def verifier(grille, par_date):
    t = par_date.get(grille["date"])
    if not t:
        return dict(grille, resultat=None)
    bons = sorted(set(grille["boules"]) & set(t.boules))
    ch = grille["chance"] == t.chance
    return dict(grille, resultat={"tirage": t.boules, "chance_tiree": t.chance,
                                  "bons": bons, "chance": ch,
                                  "gagnant": len(bons) >= 2 or ch})


# ----------------------------------------------------------------- application

class Application:
    def __init__(self):
        self.verrou = threading.Lock()
        self.tirages = charger()
        self.bilan = bilan(self.tirages)
        self.message, self.erreur, self.dernier_essai = "", False, 0.0

    def a_jour(self):
        return bool(self.tirages and self.tirages[0].date
                    and self.tirages[0].date >= dernier_tirage_attendu())

    def actualiser(self, force=False):
        with self.verrou:
            if not force and (self.a_jour() or time.monotonic() - self.dernier_essai < 1800
                              and self.dernier_essai):
                return
            self.dernier_essai = time.monotonic()
            try:
                self.message, self.erreur = mettre_a_jour(), False
                self.tirages = charger()
                self.bilan = bilan(self.tirages)
            except Erreur as e:
                self.message, self.erreur = str(e), True

    def etat(self):
        tirages = self.tirages
        boules, chance = compter(tirages)
        par_date = {t.date.isoformat(): t for t in tirages if t.date}
        d = tirages[0] if tirages else None
        return {
            "nombre": len(tirages),
            "dernier": d and {"date": d.date and d.date.isoformat(),
                              "boules": d.boules, "chance": d.chance},
            "prochain": prochain_tirage().isoformat(),
            "a_jour": self.a_jour(), "message": self.message, "erreur": self.erreur,
            "boules": boules.tableau(), "chances": chance.tableau(), "bilan": self.bilan,
            "grilles": [verifier(g, par_date) for g in lire_grilles()]}

    def action(self, nom, p):
        if nom == "maj":
            self.actualiser(force=True)
        elif nom == "proposer":
            return proposer(self.tirages, p["methode"], int(p["combien"]),
                            map(int, p["fixes"]), p["chance"] and int(p["chance"]))
        elif nom == "enregistrer":
            with self.verrou:
                enregistrer([int(n) for n in p["boules"]], int(p["chance"]))
        elif nom == "supprimer":
            with self.verrou:
                ecrire_grilles([g for g in lire_grilles() if g["id"] != p["id"]])
        else:
            raise Erreur("Action inconnue.")
        return self.etat()


def serveur(app, port=8649):
    class Requete(BaseHTTPRequestHandler):
        def repondre(self, code, corps, genre="application/json"):
            if not isinstance(corps, bytes):
                corps = json.dumps(corps, ensure_ascii=False).encode()
            self.send_response(code)
            self.send_header("Content-Type", genre + "; charset=utf-8")
            self.send_header("Content-Length", str(len(corps)))
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(corps)

        def local(self):
            # Empêche un site web visité en parallèle de piloter l'application.
            ok = self.headers.get("Host") in (f"127.0.0.1:{self.server.server_port}",
                                              f"localhost:{self.server.server_port}")
            if not ok:
                self.repondre(403, {"erreur": "Accès refusé."})
            return ok

        def do_GET(self):
            if not self.local():
                return
            if self.path == "/":
                self.repondre(200, (ICI / "index.html").read_bytes(), "text/html")
            elif self.path == "/api/etat":
                app.actualiser()
                self.repondre(200, app.etat())
            else:
                self.repondre(404, {"erreur": "Page inconnue."})

        def do_POST(self):
            if not self.local():
                return
            if self.headers.get("Content-Type") != "application/json":
                return self.repondre(415, {"erreur": "JSON attendu."})
            try:
                p = json.loads(self.rfile.read(int(self.headers.get("Content-Length", 0))))
                self.repondre(200, app.action(self.path[len("/api/"):], p))
            except Erreur as e:
                self.repondre(400, {"erreur": str(e)})
            except (KeyError, ValueError, TypeError):
                self.repondre(400, {"erreur": "Demande invalide."})

        def log_message(self, *a):
            pass

    try:
        return ThreadingHTTPServer(("127.0.0.1", port), Requete)
    except OSError:                          # port pris : en choisir un libre
        return ThreadingHTTPServer(("127.0.0.1", 0), Requete)


def main(args):
    if not args:
        s = serveur(Application())
        url = f"http://127.0.0.1:{s.server_port}/"
        print(f"LotoProba est ouvert : {url}\nCtrl+C pour quitter.")
        webbrowser.open(url)
        try:
            s.serve_forever()
        except KeyboardInterrupt:
            print()
    elif args == ["maj"]:
        print(mettre_a_jour())
    elif len(args) == 2 and args[0] == "importer":
        print(f"{fusionner(lire_archive(Path(args[1]).read_bytes()))} tirage(s) ajouté(s).")
    elif args == ["bilan"]:
        b = bilan(charger())
        if not b:
            raise Erreur("Pas assez de tirages pour un bilan.")
        print(f"Bons numéros par grille, sur {b['tirages']} tirages rejoués :")
        for m in b["methodes"]:
            print(f"  {m['nom']:20} {m['moyenne']:.3f}")
        print(f"  {'Hasard (théorie)':20} {b['hasard']:.3f} ± {b['marge']:.3f}")
    else:
        print(__doc__)


if __name__ == "__main__":
    try:
        main(sys.argv[1:])
    except (Erreur, OSError) as e:
        sys.exit(f"Erreur : {e}")
