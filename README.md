# Jeu de la vie (C++ / POO)

## Compilation

```bash
sudo apt-get install libsfml-dev     # une seule fois
make                                  # version complète (console + graphique)
make sans-gui                         # sans SFML (console uniquement)
make tests                            # compile et lance les tests unitaires
```

## Compilation sous Windows (MSYS2, recommandé)

Le code est compatible avec SFML 2.6 **et** SFML 3. Il faut un SFML construit pour **votre**
compilateur : le plus simple est de prendre les deux depuis MSYS2.

1. Dans le terminal **MSYS2 UCRT64** : `pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml`
2. Dans PowerShell, depuis le dossier du projet (le `g++` d'MSYS2 doit être dans le PATH) :

```powershell
g++ -std=c++17 -O2 -Iinclude (Get-ChildItem src/*.cpp).FullName -o jeu_de_la_vie.exe -lsfml-graphics -lsfml-window -lsfml-system
```

Pas besoin de `-I`/`-L` pour SFML : ils sont déjà dans les chemins d'MSYS2.
Pour lancer le `.exe` hors d'un terminal MSYS2, copier à côté de lui les DLL SFML (et celles de
`C:\msys64\ucrt64\bin` demandées au lancement).

## Utilisation

```bash
./jeu_de_la_vie data/planeur.txt                  # mode graphique
./jeu_de_la_vie data/planeur.txt --torique        # grille torique
./jeu_de_la_vie data/planeur.txt --console 10     # mode console : 10 itérations
./jeu_de_la_vie --tests                           # tests unitaires
./jeu_de_la_vie --aide
```

Mode console : les fichiers `iteration_1.txt`, `iteration_2.txt`, … sont écrits dans
`<nom_du_fichier_d_entree>_out/`. La simulation s'arrête plus tôt si la grille devient stable.

Mode graphique : `↑` / `↓` accélère / ralentit, `Espace` met en pause, `Echap` quitte.

## Format du fichier

Première ligne : `hauteur largeur`, puis la matrice.
`0` mort, `1` vivant, et (extension obstacles) `2` obstacle mort, `3` obstacle vivant.

## Organisation (correspond au diagramme de classes)

| Rôle | Fichiers (`include/` + `src/`) |
|---|---|
| États (State) | `EtatCellule`, `EtatVivant`, `EtatMort`, `EtatObstacle`, `FabriqueEtats` |
| Règles (Strategy) | `Regle`, `RegleConway` |
| Voisinage (Strategy) | `Topologie`, `TopologieBornee`, `TopologieToroidale` |
| Domaine | `Cellule`, `Grille`, `Jeu` |
| Entrées / sorties | `LecteurGrille`, `EcrivainGrille`, `ExceptionFichierGrille` |
| Présentation | `IExecuteur`, `ExecuteurConsole`, `ExecuteurGraphique`, `AfficheurGrille` |
| Tests | `TestsJeu` |
| Assemblage | `main.cpp` |

Seuls `ExecuteurGraphique` et `AfficheurGrille` utilisent SFML.

## Écarts par rapport au diagramme de classes (à reporter dans le diagramme)

- `verifierGrilleApres(initiale, attendue, n, regle)` : `regle` est un `unique_ptr<Regle>` (`Jeu` possède sa règle).
- `LecteurGrille::lire` a une surcharge sur `std::istream&` (utile pour les tests) et accepte une topologie.
- `Grille` : constructeur `Grille(largeur, hauteur, topologie)` ; `topologie` est un `shared_ptr<const Topologie>`.
- `Jeu::grille()` renvoie une référence constante.
- `ExecuteurGraphique` : ajout de `pause_` et `mettreAJourTitre()`.
- `ExecuteurConsole` / `ExecuteurGraphique` reçoivent le `Jeu` par référence (`Jeu&`).
