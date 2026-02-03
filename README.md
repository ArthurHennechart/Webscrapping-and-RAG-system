# Projet Programmation C - Webscrapping et NLP

**Étudiants :** Hennechart Arthur et Khyar Zouheir
**Filière :** 1A IR  
**Date :** Février 2026

##  Description

Système de Retrieval Augmented Generation (RAG) en C permettant d'extraire et d'analyser des données depuis des pages HTML en utilisant le word embedding TF-IDF.

**Fonctionnalités :**
- Parsing HTML et extraction de texte
- Tokenization et nettoyage (stopwords)
- Chunking avec overlap configurable
- Word Embedding via TF-IDF
- Recherche sémantique avec Top-K résultats
- Interface interactive

---

##  Structure du Projet

```
.
├── include/           # Fichiers headers (.h)
├── src/              # Fichiers sources (.c)
├── data/             # Données
│   ├── document.html
│   └── stopwords.txt
├── build/            # Fichiers objets (généré)
├── bin/              # Exécutables (généré)
├── Makefile
└── README.md
```

---

##  Compilation

### Compilation Standard

```bash
make
```

Génère l'exécutable `bin/rag_system`

### Compilation des tests

```bash
make test OPT="nom_du_test"
```

Génère l'exécutable `bin/test` et exécute le test correspondant à OPT
Les options pour OPT sont : tokenize, bow, stopwords, chunker, overlap, topk


### Compilation du simplificateur de fichiers HTML

```bash
make simplifier
```

Génère l'exécutable `bin/simplifier` qui est éxécuté avec la commande `./bin/simplifier (chemin vers fichier HTML)`


### Nettoyage

```bash
make clean    # Nettoyer fichiers objets
make fclean   # Nettoyage complet
make re       # Recompilation complète
```

---

##  Exécution

### Mode par Défaut

```bash
./bin/rag_system
```

Configuration par défaut : `data/document.html`, `data/stopwords.txt`, chunkSize=100, overlap=20

### Mode avec Paramètres

```bash
./bin/rag_system [fichier.html] [stopwords.txt] [chunkSize] [overlap]
```

**Exemples :**

```bash
# Configuration personnalisée
./bin/rag_system data/document.html data/stopwords.txt 150 30

# Chunks plus petits
./bin/rag_system data/document.html data/stopwords.txt 60 15
```

---


## Utilisation Interactive

Menu principal :
1. **Rechercher** - Entrez une requête et obtenez les chunks pertinents
2. **Statistiques** - Informations sur le document chargé
3. **Aide** - Guide d'utilisation
4. **Quitter**

**Exemple :**
```
Requête : formation ingénieur
Résultats : 5


---

## Configuration des Paramètres

| Taille document | ChunkSize | Overlap |
|----------------|-----------|---------|
| < 5000 mots    | 60-80     | 12-16   |
| 5000-20000     | 100-150   | 20-30   |
| > 20000 mots   | 150-250   | 30-60   |

**Formule :** `overlap = chunkSize × 0.20`

---

##  Algorithmes

### TF-IDF
```
TF(mot, chunk) = fréquence(mot) / total_mots
IDF(mot) = log(1 + nb_chunks / nb_chunks_contenant)
TF-IDF = TF × IDF
```

### Similarité Cosinus
```
similarité(A, B) = (A · B) / (||A|| × ||B||)
```

---

##  Auteurs

Hennechart Arthur et Khyar Zouheir - Projet Programmation C - 1A IR - Télécom Physique Strasbourg
