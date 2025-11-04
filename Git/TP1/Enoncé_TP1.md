Premier pas avec Git
====================

Pour chacune des questions, vérifiez régulièrement l'évolution de votre dépôt avec les commandes `git status` et `git log`.

Pour trouver les commandes et leur options, référez-vous à [la documentation officielle](https://git-scm.com/docs).

:exclamation: :exclamation:  **PLACEZ VOUS DANS UN REPERTOIRE NON-SUIVI PAR GIT !!!** :exclamation: :exclamation:

1. Configurez vos nom  et e-mail **globalement** comme paramètre par défaut pour votre système d'exploitation. Vérifiez que la configuration est correcte. 
1. Créez un répertoire `Base` géré par Git.
   - Qu'indique la sortie de `git status` ?
   - Qu'indique la sortie de `git log` ? Est-ce normal ?
1. Configurez vos nom et e-mail **localement** avec "Linus Torvald" et "torvalds@transmeta.com". Vérifiez que la configuration est correcte.
1. Dans le répertoire `Base`, créez un fichier **`ESSAI.md`** vide. Quel est l'état du fichier ?
1. Ajoutez votre fichier à la zone de transit.
   - Quel est l'état du fichier ?
1. Commitez la zone de transit avec pour message "Ajout de ESSAI.md".
   - Quel est l'état du fichier ?
   - Qu'indique le log de votre dépôt ?
1. Créez un nouveau fichier **`monfichier.c`** et insérez-y du code C.
   - Quel est l'état du fichier `monfichier.c` ?
   - Quel est l'état du fichier `ESSAI.md` ?
1. Créez un commit avec ce nouveau fichier `monfichier.c` avec pour message "Ajout de monfichier.c". Quelles commandes sont nécessaires ?
1. Ajoutez un titre de 1er niveau (en markdown) au fichier `ESSAI.md`. Quel est l'état de ce fichier ?
1. Commitez les modifications apportées à `ESSAI.md` avec pour message "Ajout d'un titre à README.md"
1. Modifiez le titre de `ESSAI.md`. Quel est l'état de ce fichier ?
1. Ajoutez le fichier `ESSAI.md` modifié à la zone de transit. Quel est l'état de ce fichier ?
1. Retirez le fichier `ESSAI.md` modifié de la zone de transit, sans modifier le fichier du répertoire courant.
    - Quelle commande doit être utilisée ?
    - Quel est l'état du fichier `ESSAI.md` ?
1. Annulez les modifications effectuées sur `ESSAI.md` depuis le dernier commit.
    - Quelle commande doit être utilisée ?
    - Quel est l'état du fichier `ESSAI.md` ?
1. Supprimez le fichier `monfichier.c`.
    - Quelle commande doit être utilisée ?
    - Quel est l'état du fichier `monfichier.c` ?
1. Commitez cette suppression. Quel est l'état du fichier `monfichier.c` ?
1. Déplacez-vous dans l'histoire du dépôt pour revenir au 2ème commit ("Ajout de monfichier.c")
    - Quelles sont les commandes nécessaires ?
    - Que contient votre répertoire de travail ?
1. Re-déplacez-vous au commit le plus récent.
    - Que contient votre répertoire de travail ?

1. Vérifiez les sorties de vos opérations Git avec `git log --oneline --graph --branches` : comparer à la version en ligne 'Code / Repository Graph'
