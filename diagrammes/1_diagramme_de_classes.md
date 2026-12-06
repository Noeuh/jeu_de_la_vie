# Diagramme de classes

```mermaid
classDiagram
    direction TB

    %% ===== Etats (State + polymorphisme) =====
    class EtatCellule {
        <<abstract>>
        +estVivante() bool*
        +estObstacle() bool
        +evoluer(regle: Regle, nbVoisinesVivantes: int) EtatCellule&*
        +symbole() char*
    }
    class EtatVivant {
        +estVivante() bool
        +evoluer(regle, n) EtatCellule&
        +symbole() char
    }
    class EtatMort {
        +estVivante() bool
        +evoluer(regle, n) EtatCellule&
        +symbole() char
    }
    class EtatObstacle {
        -vivant: bool
        +estVivante() bool
        +estObstacle() bool
        +evoluer(regle, n) EtatCellule&
        +symbole() char
    }
    class FabriqueEtats {
        <<singleton / poids-mouche>>
        +vivant()$ EtatCellule&
        +mort()$ EtatCellule&
        +obstacleVivant()$ EtatCellule&
        +obstacleMort()$ EtatCellule&
        +depuisSymbole(c: char)$ EtatCellule&
    }
    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    EtatCellule <|-- EtatObstacle
    FabriqueEtats ..> EtatCellule : fournit

    %% ===== Regles (Strategy) =====
    class Regle {
        <<interface>>
        +seraVivante(estVivante: bool, nbVoisinesVivantes: int) bool*
    }
    class RegleConway {
        +seraVivante(estVivante, n) bool
    }
    Regle <|.. RegleConway
    EtatCellule ..> Regle : consulte

    %% ===== Domaine =====
    class Jeu {
        -grille: Grille
        -regle: unique_ptr~Regle~
        -iteration: int
        +avancer() bool
        +executer(nbMaxIterations: int)
        +grille() Grille
        +iteration() int
    }
    class Grille {
        -largeur: int
        -hauteur: int
        -cellules: vector~Cellule~
        -topologie: shared_ptr~Topologie~
        +cellule(x, y) Cellule
        +largeur() int
        +hauteur() int
        +calculerSuivante(regle: Regle) Grille
        +estEgale(autre: Grille) bool
    }
    class Cellule {
        -etat: EtatCellule*
        +estVivante() bool
        +etat() EtatCellule&
        +definirEtat(e: EtatCellule&)
    }
    Jeu *-- Grille
    Jeu --> Regle : applique
    Grille *-- Cellule : largeur x hauteur
    Cellule --> EtatCellule : état partagé

    %% ===== Topologie (Strategy) =====
    class Topologie {
        <<interface>>
        +compterVoisinesVivantes(grille: Grille, x: int, y: int) int*
    }
    class TopologieBornee {
        +compterVoisinesVivantes(grille, x, y) int
    }
    class TopologieToroidale {
        +compterVoisinesVivantes(grille, x, y) int
    }
    Topologie <|.. TopologieBornee
    Topologie <|.. TopologieToroidale
    Grille --> Topologie : délègue le voisinage

    %% ===== Entrées / sorties =====
    class LecteurGrille {
        +lire(chemin: string)$ Grille
    }
    class EcrivainGrille {
        +ecrire(grille: Grille, chemin: string)$
        +ecrire(grille: Grille, flux: ostream)$
    }
    class ExceptionFichierGrille {
        <<exception>>
    }
    LecteurGrille ..> Grille : crée
    LecteurGrille ..> ExceptionFichierGrille : lance

    %% ===== Présentation =====
    class IExecuteur {
        <<interface>>
        +lancer()*
    }
    class ExecuteurConsole {
        -dossierSortie: string
        -nbIterations: int
        +lancer()
    }
    class ExecuteurGraphique {
        -fenetre: sf.RenderWindow
        -delai: sf.Time
        +lancer()
        -gererEvenements()
        -ajusterDelai(variation)
    }
    class AfficheurGrille {
        -tailleCellule: int
        +dessiner(cible: sf.RenderTarget, grille: Grille)
    }
    IExecuteur <|.. ExecuteurConsole
    IExecuteur <|.. ExecuteurGraphique
    ExecuteurConsole --> Jeu
    ExecuteurConsole ..> EcrivainGrille
    ExecuteurGraphique --> Jeu
    ExecuteurGraphique *-- AfficheurGrille

    %% ===== Tests =====
    class TestsJeu {
        <<fonctions libres>>
        +verifierGrilleApres(initiale: Grille, attendue: Grille, n: int, regle: Regle) bool
    }
    TestsJeu ..> Jeu
```
