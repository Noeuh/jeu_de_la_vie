# Diagramme de séquence

```mermaid
sequenceDiagram
    actor U as Utilisateur
    participant M as main
    participant L as LecteurGrille
    participant J as Jeu
    participant E as Executeur
    participant G as Grille
    participant T as Topologie
    participant C as Cellule
    participant S as EtatCellule
    participant R as Regle

    U->>M: lance ./main fichier.txt avec le mode choisi
    M->>L: lire(fichier.txt)
    alt fichier invalide
        L-->>M: throw ExceptionFichierGrille
        M-->>U: message d'erreur
    else fichier valide
        L-->>M: Grille
        M->>J: new Jeu(grille, RegleConway)
        M->>E: new Executeur(jeu, options)
        M->>E: lancer()

        loop tant que non terminé (stable, n atteint ou fenêtre fermée)
            E->>J: avancer()
            J->>G: calculerSuivante(regle)
            Note over G: tampon suivante (double buffering)
            loop pour chaque cellule x, y
                G->>T: compterVoisinesVivantes(grille, x, y)
                T-->>G: n
                G->>C: etat()
                C-->>G: e
                G->>S: evoluer(regle, n)
                S->>R: seraVivante(estVivante, n)
                R-->>S: bool
                S-->>G: nouvel état
            end
            G-->>J: grilleSuivante
            J->>J: comparer à grille, remplacer, iteration++
            J-->>E: grille modifiée ?
            E->>E: sortie : écrire fichier (console) ou dessiner (GUI)
        end
    end
```
