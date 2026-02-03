#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pipeline.h"

void displayMenu();
void interactiveMode(RAGPipeline *pipeline);
void displayHelp();

int main(int argc, char *argv[])
{
    printf("\n");
    printf("███████╗ ██████╗     ██████╗  █████╗  ██████╗ \n");
    printf("██╔════╝██╔═══██╗    ██╔══██╗██╔══██╗██╔════╝ \n");
    printf("█████╗  ██║   ██║    ██████╔╝███████║██║  ███╗\n");
    printf("██╔══╝  ██║   ██║    ██╔══██╗██╔══██║██║   ██║\n");
    printf("███████╗╚██████╔╝    ██║  ██║██║  ██║╚██████╔╝\n");
    printf("╚══════╝ ╚═════╝     ╚═╝  ╚═╝╚═╝  ╚═╝ ╚═════╝ \n");
    printf("\n");
    printf(" Système de Recherche Documentaire Étendu (RAG)\n");
    printf("   Retrieval Augmented Generation\n");
    printf("═══════════════════════════════════════════════\n\n");

    RAGPipeline pipeline;
    
    // Configuration par défaut
    const char *htmlFile = "data/document.html";
    const char *stopwordsFile = "data/stopwords.txt";
    int chunkSize = 100;
    int overlap = 20;

    // Gestion des arguments en ligne de commande
    if (argc > 1) {
        htmlFile = argv[1];
        
        size_t l = strlen(htmlFile);

        if (l < 6)
        {
            fprintf(stderr, "'%s' n'est pas un fichier HTML valide.\n", htmlFile);
            return 1;
        }

        if (strcmp(htmlFile + l - 5, ".html") != 0)
        {
            fprintf(stderr, "'%s' n'est pas un fichier HTML valide.\n", htmlFile);
            return 1;
        }
    }   
    if (argc > 2) {
        stopwordsFile = argv[2];
    }
    if (argc > 3) {
        chunkSize = atoi(argv[3]);
    }
    if (argc > 4) {
        overlap = atoi(argv[4]);
    }

    // Initialiser le pipeline
    if (!pipelineSetup(&pipeline, htmlFile, stopwordsFile, chunkSize, overlap)) {
        printf("\n Échec de l'initialisation du pipeline\n");
        printf(" Usage: %s [fichier.html] [stopwords.txt] [chunkSize] [overlap]\n", argv[0]);
        return 1;
    }

    // Mode interactif
    interactiveMode(&pipeline);

    // Nettoyage
    pipelineFree(&pipeline);
    
    printf("\n Au revoir!\n\n");
    return 0;
}

void displayMenu()
{
    printf("\n┌─────────────────────────────────────┐\n");
    printf("│           MENU PRINCIPAL            │\n");
    printf("├─────────────────────────────────────┤\n");
    printf("│ 1. Rechercher                       │\n");
    printf("│ 2. Afficher les statistiques        │\n");
    printf("│ 3. Aide                             │\n");
    printf("│ 4. Quitter                          │\n");
    printf("└─────────────────────────────────────┘\n");
    printf("\nVotre choix: ");
}

void displayHelp()
{
    printf("\n╔════════════════════════════════════════════════════════════╗\n");
    printf("║                        AIDE                                ║\n");
    printf("╠════════════════════════════════════════════════════════════╣\n");
    printf("║                                                            ║\n");
    printf("║  Ce système de RAG (Retrieval Augmented Generation)        ║\n");
    printf("║  permet de rechercher des informations dans un document    ║\n");
    printf("║  HTML en utilisant TF-IDF et la similarité cosinus.        ║\n");
    printf("║                                                            ║\n");
    printf("║  COMMENT ÇA MARCHE:                                        ║\n");
    printf("║  1. Le document HTML est parsé et le texte extrait         ║\n");
    printf("║  2. Le texte est découpé en chunks (morceaux)              ║\n");
    printf("║  3. Chaque chunk est vectorisé avec TF-IDF                 ║\n");
    printf("║  4. Votre requête est également vectorisée                 ║\n");
    printf("║  5. On calcule la similarité cosinus                       ║\n");
    printf("║  6. Les chunks les plus pertinents sont retournés          ║\n");
    printf("║                                                            ║\n");
    printf("║  CONSEILS POUR DE BONNES RECHERCHES:                       ║\n");
    printf("║  • Utilisez des mots-clés spécifiques                      ║\n");
    printf("║  • Évitez les mots trop communs                            ║\n");
    printf("║  • Formulez des phrases courtes et précises                ║\n");
    printf("║  • Essayez différentes formulations                        ║\n");
    printf("║                                                            ║\n");
    printf("║  EXEMPLES DE REQUÊTES:                                     ║\n");
    printf("║  • \"machine learning algorithmes\"                          ║\n");
    printf("║  • \"intelligence artificielle applications\"                ║\n");
    printf("║  • \"réseaux neurones apprentissage\"                        ║\n");
    printf("║                                                            ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
}

void interactiveMode(RAGPipeline *pipeline)
{
    char query[512];
    char choice[10];
    int numResults = 5; // Nombre de résultats par défaut

    while (1) {
        displayMenu();
        
        if (!fgets(choice, sizeof(choice), stdin)) {
            break;
        }

        // Enlever le \n
        choice[strcspn(choice, "\n")] = 0;

        if (strcmp(choice, "1") == 0) {
            // Recherche
            printf("\n Entrez votre requête (ou 'retour' pour revenir): ");
            
            if (!fgets(query, sizeof(query), stdin)) {
                break;
            }
            
            // Enlever le \n
            query[strcspn(query, "\n")] = 0;

            if (strcmp(query, "retour") == 0 || strlen(query) == 0) {
                continue;
            }

            // Demander le nombre de résultats
            printf(" Nombre de résultats souhaités (1-20, défaut=5): ");
            char numStr[10];
            if (fgets(numStr, sizeof(numStr), stdin)) {
                numStr[strcspn(numStr, "\n")] = 0;
                if (strlen(numStr) > 0) {
                    int num = atoi(numStr);
                    if (num >= 1 && num <= 20) {
                        numResults = num;
                    }
                }
            }

            // Effectuer la recherche
            QueryResults results = pipelineQuery(pipeline, query, numResults);
            
            // Afficher les résultats
            queryDisplayResults(&results);
            
            // Libérer les résultats
            queryFreeResults(&results);

        } else if (strcmp(choice, "2") == 0) {
            // Statistiques
            pipelineDisplayStats(pipeline);

        } else if (strcmp(choice, "3") == 0) {
            // Aide
            displayHelp();

        } else if (strcmp(choice, "4") == 0) {
            // Quitter
            break;

        } else {
            printf("\n  Choix invalide. Veuillez réessayer.\n");
        }
    }
}
