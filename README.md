# ProjetFinalCpp

## Programmes de test et démonstration

Chaque fichier ci-dessous contient son propre `main` : compilez et lancez-les séparément, sans les lier ensemble dans un même exécutable.

- `test1.cpp` : comparaison des pricers Black-Scholes et CRR sur des options européennes vanilles et digitales, et affichage de l'arbre binaire.
- `test2.cpp` : valorisation Monte Carlo d'options européennes et asiatiques ; le programme ajoute des trajectoires jusqu'à ce que l'intervalle de confiance soit suffisamment étroit.
- `test3.cpp` : valorisation CRR de calls et puts européens et américains.

Le projet a été testé dans l'environnement GitHub Codespaces.

Pour exécuter les programmes de test :

1. Ouvrir le dépôt GitHub.
2. Cliquer sur **Code → Codespaces → Create codespace on main**.
3. Attendre l'initialisation de l'environnement.
4. Exécuter les commandes suivantes dans le terminal, à la racine du projet :

- Test 1 : `./run.sh test1`
- Test 2 : `./run.sh test2`
- Test 3 : `./run.sh test3`

Le script `run.sh` permet de compiler et d'exécuter automatiquement
chaque programme de test.
