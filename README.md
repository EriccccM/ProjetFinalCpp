# ProjetFinalCpp

## Programmes de test et démonstration

Chaque fichier ci-dessous contient son propre `main` : compilez et lancez-les séparément, sans les lier ensemble dans un même exécutable.

- `test1.cpp` : comparaison des pricers Black-Scholes et CRR sur des options européennes vanilles et digitales, et affichage de l'arbre binaire.
- `test2.cpp` : valorisation Monte Carlo d'options européennes et asiatiques ; le programme ajoute des trajectoires jusqu'à ce que l'intervalle de confiance soit suffisamment étroit.
- `test3.cpp` : valorisation CRR de calls et puts européens et américains.

Ces programmes affichent des résultats à contrôler ; ils ne contiennent pas d'assertions automatiques. Le code de test doit être compilé avec les fichiers `.cpp` des parties qu'il utilise.

Pour lancer les tests, il faut écrire dans le terminal : 
- pour le test 1 : ./run.sh test1
- pour le test 2 : ./run.sh test2
- pour le test 3 : ./run.sh test3