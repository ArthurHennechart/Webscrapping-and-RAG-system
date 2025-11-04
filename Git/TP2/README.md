Git - Les branches et les remotes
=================================

Exercice 1
----------

Pour répondre aux questions suivantes, désarchivez le dépôt [`LinuxHistory.zip`](./LinuxHistory.zip) et explorez-le.  
Pour consigner vos réponses, après avoir répondu aux questions 1 et 2, créer une nouvelle branche appelée `MonEnquete`
pour le dépôt `LinuxHistory` dans laquelle vous allez créer et modifier un fichier `Reponses.txt`.
Pour chaque question, rajouter dans ce fichier la question, vos réponses, les commandes qui vous ont permis de trouver la solution
et le résultat de l'affichage produit par l'exécution de ces commandes.
Avant d'aborder la résolution de la question suivante, faites un commit à votre nom, dans la branche`MonEnquete`,
du fichier `Reponse.txt` ainsi modifié.

1. Combien y a-t-il de branches accessibles dans ce dépôt et comment s'appellent-elles ?
1. Sur quelle branche et/ou commit se trouve initialement le pointeur `HEAD` ?
1. En quelle année et par qui a été créé Unix ?
1. En quelle année et par qui a été écrit le livre "Computer Networks" ?
1. Dans le fichier `Linux.md`, de quoi est qualifié le système Linux ?
1. Qui a dit "Estime-toi heureux de ne pas être un de mes étudiants. Tu n'obtiendrais pas une bonne note pour une telle conception :-)"
1. Qui lui a répondu et quoi ?
1. En quelle année Linus Torvald a-t-il lu "Operating Systems: Design and Implementation"

Nous souhaitons fusionnez les histoires de Minix et de Linux qui ont divergées.

9. Déplacez-vous sur la branche `main`
1. Fusionnez la branche `Minix` dans la branche `main`. S'il y a des soucis, indiquer :
	- Lesquels ?
	- Pourquoi ?
	- Resolvez-les et indiquez comment vous les avez résolu.
	- Qu'est-ce que cette fusion a créé ?
1. Fusionnez la branche `Linux` dans la branche `main`.S'il y a des soucis, indiquer :
	- Lesquels ?
	- Pourquoi ?
	- Resolvez-les et indiquez comment vous les avez résolu.
	- Qu'est-ce que cette fusion a créé ?

Exercice 2
----------

L'objectif est de mettre en place un clone de ce dépôt Gitlab sur votre ordinateur.

Avant d'effectuer les étapes ci-dessous, commncer par créer et ajouter une clé SSH à votre compte Gitlab en suivant les instructions du fichier [`SSH.md`](SSH.md).

1. Créez un **clône distant** sur Gitlab. Pour cela, cliquez sur le bouton "Fork" en haut de la page, à côté du bouton bleu "Clone".
1. Ajoutez votre enseignant de TP ('cheinkele@unistra.fr') en tant que "Reporter" de votre dépôt (menu "Members").
1. Créez un **clône local** sur votre ordinateur du dépôt forké à la question précédente.
1. Ajoutez le dépôt original comme remote de votre dépôt local. Appellez-le "prof".
1. Si tout s'est bien passé, la commande `git remote` vous affiche :  
    ```sh
    origin
    prof
    ```
1. Fusionner la branche `MonEnquete` dans le dépôt `LinuxHistory` et déposer une archive zip du dépôt modifié sur votre *clone local*.  
Mettez à jour le dépot distant.
