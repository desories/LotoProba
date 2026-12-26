This project aims to calculate the highest probability of a given number combination being drawn in a French National Lottery (FDJ) lottery draw.

To do this, the software retrieves the winning numbers from the last draw from the FDJ website. Using data files compiling previously drawn numbers and other data, it performs a calculation that produces a probable combination.

The code is written in C++ and compiled with GNU C++ or CLang++.


## Application (français)

L'application télécharge elle-même l'historique officiel de la FDJ, propose des grilles et vérifie leurs résultats après le tirage. Il faut Python 3.9 ou plus récent, rien d'autre.

- **Mac** : double-cliquer sur `Lancer LotoProba.command`.
- **Linux** : `python3 app/loto.py`

Autres commandes, depuis le dossier `app` :

```bash
python3 loto.py maj                # télécharger les tirages sans ouvrir l'application
python3 loto.py importer FICHIER   # secours : importer un fichier téléchargé sur fdj.fr
python3 loto.py bilan              # comparer les méthodes au hasard sur les tirages passés
python3 -m unittest                # lancer les tests
```

Aucune méthode n'augmente la probabilité de gagner : toutes les combinaisons ont la même. La méthode « Peu jouée » vise seulement à partager les gains avec moins de monde.

Les fichiers C++ sont l'ancien programme. L'application ne s'en sert pas.
