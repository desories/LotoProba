import io
import tempfile
import unittest
import zipfile
from datetime import date, datetime
from pathlib import Path
from unittest import mock

import loto
from loto import Tirage

ENTETE = "annee_numero_de_tirage;jour_de_tirage;date_de_tirage;boule_1;boule_2;boule_3;boule_4;boule_5;numero_chance;\n"


def zip_fdj(*lignes):
    f = io.BytesIO()
    with zipfile.ZipFile(f, "w") as z:
        z.writestr("loto.csv", ENTETE + "".join(l + "\n" for l in lignes))
    return f.getvalue()


UN = "26001;LUNDI;10/08/2026;22;5;4;35;18;2;"
DEUX = "26002;MERCREDI;12/08/2026;1;2;3;4;49;10;"


class Base(unittest.TestCase):
    def setUp(self):
        d = tempfile.TemporaryDirectory()
        self.addCleanup(d.cleanup)
        self.dossier = Path(d.name)
        for nom in ("TIRAGES", "GRILLES", "ANCIEN"):
            p = mock.patch.object(loto, nom, self.dossier / nom)
            p.start()
            self.addCleanup(p.stop)


class Calendrier(unittest.TestCase):
    def t(self, *a):
        return datetime(*a, tzinfo=loto.PARIS)

    def test_prochain(self):
        self.assertEqual(loto.prochain_tirage(self.t(2026, 10, 5, 12)), date(2026, 10, 5))
        self.assertEqual(loto.prochain_tirage(self.t(2026, 10, 5, 20)), date(2026, 10, 7))

    def test_dernier_change_de_mois(self):
        # Jeudi 1er octobre : le C++ demandait « mercredi-0-octobre ».
        self.assertEqual(loto.dernier_tirage_attendu(self.t(2026, 10, 1, 9)), date(2026, 9, 30))
        self.assertEqual(loto.dernier_tirage_attendu(self.t(2027, 1, 1, 9)), date(2026, 12, 30))
        self.assertEqual(loto.dernier_tirage_attendu(self.t(2026, 10, 5, 21)), date(2026, 10, 3))


class Donnees(Base):
    def test_archive(self):
        r = loto.lire_archive(zip_fdj(UN, DEUX))
        self.assertEqual(r[date(2026, 8, 10)].boules, (4, 5, 18, 22, 35))

    def test_archive_refusee(self):
        for octets in (b"<html>404</html>", b"PKabime", zip_fdj(),
                       zip_fdj("1;LUNDI;10/08/2026;1;1;3;4;5;2;")):
            with self.assertRaises(loto.Erreur):
                loto.lire_archive(octets)

    def test_mise_a_jour_deux_fois(self):
        with mock.patch.object(loto, "telecharger", return_value=zip_fdj(UN, DEUX)):
            self.assertEqual(loto.mettre_a_jour(), "2 tirages ajoutés.")
            self.assertEqual(loto.mettre_a_jour(), "Aucun nouveau tirage.")
        self.assertEqual([t.date.day for t in loto.charger()], [12, 10])

    def test_adresse_changee(self):
        nouvelle = "https://www.sto.api.fdj.fr/x/documentations/nouvelle"
        ancienne = "https://www.sto.api.fdj.fr/x/documentations/ancienne"

        super_loto = "https://www.sto.api.fdj.fr/x/documentations/super"
        vendredi = "26003;VENDREDI;13/11/2026;6;7;8;9;10;1;"

        def faux(url):
            if url == loto.PAGE_HISTORIQUE:
                return (f'<a href="{ancienne}">a</a><a href="{nouvelle}">b</a>'
                        f'<a href="{super_loto}">c</a>').encode()
            if url in (nouvelle, ancienne):
                return zip_fdj(DEUX if url == nouvelle else UN)
            if url == super_loto:
                return zip_fdj(vendredi)
            raise loto.Erreur("404")
        with mock.patch.object(loto, "telecharger", faux):
            loto.mettre_a_jour()
        self.assertEqual([t.date.day for t in loto.charger()], [12])

    def test_panne_garde_les_donnees(self):
        loto.fusionner(loto.lire_archive(zip_fdj(UN)))
        with mock.patch.object(loto, "telecharger", side_effect=loto.Erreur("coupé")):
            app = loto.Application()
            app.actualiser()
        self.assertTrue(app.erreur)
        self.assertEqual(len(app.tirages), 1)

    def test_ancien_fichier_dedoublonne(self):
        loto.ANCIEN.write_text("4;5;18;22;35;2\n4;5;18;22;35;2\n1;2;3;4;5;6\n")
        self.assertEqual(len(loto.charger()), 2)


class Statistiques(unittest.TestCase):
    def test_compteur(self):
        c = loto.Compteur(49)
        for t in [(1, 2, 3, 4, 5)] + [(6, 7, 8, 9, 10)] * 11 + [(1, 11, 12, 13, 14)]:
            c.ajouter(t)
        self.assertEqual((c.sorties[1], c.ecart[1], c.ecart_max[1], c.forme(1)), (2, 0, 11, 1))
        self.assertEqual((c.sorties[6], c.ecart[6], c.forme(6)), (11, 1, 9))
        self.assertEqual((c.ecart[49], c.ecart_max[49]), (13, 13))

    def test_ecart_compte_pour_tous(self):
        # Dans le C++, un « break » n'appliquait l'écart qu'au numéro 1.
        c = loto.Compteur(49)
        c.ajouter((1, 2, 3, 4, 5))
        avant = c.note(30)
        c.ecart[30] = 27
        self.assertAlmostEqual(c.note(30), avant - 2)


class Grilles(Base):
    TIRAGES = [Tirage(date(2026, 8, 12), (1, 2, 3, 4, 49), 10),
               Tirage(date(2026, 8, 10), (4, 5, 18, 22, 35), 2)]

    def test_proposer(self):
        for m in ("discrete", "notation", "hasard"):
            for fixes, ch in (((), None), ((7, 49), 3), ((1, 2, 3, 4, 5), None)):
                r = loto.proposer(self.TIRAGES, m, 3, fixes, ch)
                self.assertEqual(len(r), 3)
                for g in r:
                    self.assertTrue(loto.grille_valide(g["boules"], g["chance"]))
                    self.assertLessEqual(set(fixes), set(g["boules"]))
                    self.assertIn(ch, (None, g["chance"]))

    def test_demandes_refusees(self):
        for a in (("x", 1), ("hasard", 0), ("hasard", 1, (50,)), ("hasard", 1, (), 11)):
            with self.assertRaises(loto.Erreur):
                loto.proposer(self.TIRAGES, *a)

    def test_popularite(self):
        self.assertGreater(loto.popularite((1, 2, 3, 4, 5)), loto.popularite((8, 27, 34, 41, 46)))

    def test_enregistrer_puis_verifier(self):
        loto.enregistrer([49, 1, 2, 20, 30], 10)
        with self.assertRaises(loto.Erreur):
            loto.enregistrer([1, 2, 20, 30, 49], 10)
        g = loto.lire_grilles()[0]
        self.assertIsNone(loto.verifier(g, {})["resultat"])
        r = loto.verifier(g, {g["date"]: self.TIRAGES[0]})["resultat"]
        self.assertEqual((r["bons"], r["chance"], r["gagnant"]), ([1, 2, 49], True, True))


if __name__ == "__main__":
    unittest.main()
