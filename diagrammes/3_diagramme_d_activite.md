# Diagramme d'activité

```mermaid
flowchart TD
    START((●)) --> A1

    subgraph UTIL[Utilisateur]
        A1[Lance le programme avec chemin du fichier + mode]
    end

    subgraph MAIN[main / Initialisation]
        A2{Arguments valides ?}
        A3[Lire la 1re ligne : hauteur largeur]
        A4{Dimensions valides ?}
        A5[Lire la matrice 0/1 et créer les Cellules]
        A6{Matrice complète et valide ?}
        A7[Créer Regle, Topologie, Grille, Jeu]
        A8{Mode ?}
        ERR[Afficher l'erreur]
    end

    subgraph CONSOLE[Mode console]
        C1[i = 0]
        C2{i < n ET grille a changé ?}
        C3[jeu.avancer]
        C4[Écrire iteration_i dans nom_out/]
        C5[i = i + 1]
    end

    subgraph GUI[Mode graphique]
        G1[Ouvrir la fenêtre SFML]
        G2{Fenêtre ouverte ?}
        G3[Traiter événements : fermer, modifier la vitesse]
        G4{Délai écoulé ?}
        G5[jeu.avancer]
        G6[Dessiner la grille]
        G7[Fermer la fenêtre]
    end

    subgraph STEP[jeu.avancer : calcul d'une génération]
        S1[Pour chaque cellule : compter les voisines vivantes via Topologie]
        S2{Cellule obstacle ?}
        S3[Conserver l'état]
        S4{Cellule vivante ?}
        S5{2 ou 3 voisines ?}
        S6{Exactement 3 voisines ?}
        S7[Prochain état = vivant]
        S8[Prochain état = mort]
        S9[Échanger tampon et grille courante]
    end

    A1 --> A2
    A2 -- non --> ERR --> FIN
    A2 -- oui --> A3 --> A4
    A4 -- non --> ERR
    A4 -- oui --> A5 --> A6
    A6 -- non --> ERR
    A6 -- oui --> A7 --> A8
    A8 -- console --> C1 --> C2
    A8 -- graphique --> G1 --> G2

    C2 -- oui --> C3 --> C4 --> C5 --> C2
    C2 -- non --> FIN

    G2 -- oui --> G3 --> G4
    G4 -- oui --> G5 --> G6
    G4 -- non --> G6
    G6 --> G2
    G2 -- non --> G7 --> FIN

    C3 -.-> S1
    G5 -.-> S1
    S1 --> S2
    S2 -- oui --> S3 --> S9
    S2 -- non --> S4
    S4 -- oui --> S5
    S4 -- non --> S6
    S5 -- oui --> S7
    S5 -- non --> S8
    S6 -- oui --> S7
    S6 -- non --> S8
    S7 --> S9
    S8 --> S9

    FIN((◉))
```
