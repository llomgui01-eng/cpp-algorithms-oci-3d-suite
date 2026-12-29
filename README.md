# C++ Algorithms, OCI Engine & 3D Graphics Suite (Souris3DBMS)

> Bibliothèque personnelle de structures de données avancées, calcul matriciel, théorie des graphes, moteur Oracle OCI/ETL orienté objet et projection graphique 2D/3D (Visual C++ 6.0 / MFC, 1998–2008 — Auteur : Guillaume Simon).

## Points forts techniques
* **Architecture en diamant (TObj)** : séparation stricte entre Contenant (`TContenant`) et Contenu (`TContenu`) par héritage virtuel (`TRecip`, `TCtn`), avec sérialisation binaire (`TContSerial`).
* **Arbres équilibrés et généralisés** : arbres binaires (`TBTree`), arbres AVL (`TGBTree`), arbres (a,b) (`TABTree`, `TABNode`, `TBalise`, `TLeaf`) avec géométrie graphique intégrée, et QuadTrees (`TQuadNode`).
* **Algèbre linéaire & Graphes** : matrices et vecteurs ND (`TMatrice`, `TVect` : inversion, déterminant, systèmes linéaires) et graphes topologiques/géométriques (`TGraphe`, `TGraphGeoNode`, `TGraphGraphicNode`).
* **Moteur Oracle OCI & ETL C++ (applirdbms)** : encapsulation des 77 codes OCI (`TConnection` avec chiffrement du mot de passe, `TCursor`, `TBindVar`, `TMemTable`, `TMemIndex`, `TSynchro`) et lecteurs polymorphes (`TLectF` / `TLectB`).
* **Analyseur grammatical (Process)** : compilation d'instructions en arbres syntaxiques de pseudo-code (`TGrammaire`, `TProcess`, `TStmt`).
* **Projection 2D/3D & Caméras (igraph)** : repères ND (`TSysCoo`, `TDocCoo`) et caméras orthogonale (`TCameraO`), perspective (`TCameraP`) et fisheye (`TCamFish`).

## Structure du dépôt
* `core-structures/` : Noyau C++ portable (`Classb.h/.cpp`, `cmaths.h/.cpp`)
* `oci-rdbms-engine/` : Moteur Oracle OCI/ETL et grammaires (`applirdbms.h/.cpp`, `Process.h/.cpp`, `Allreqs.h`)
* `graphics-3d-engine/` : Repères 3D, caméras et commandes graphiques (`igraph.h/.cpp`, `command.h/.cpp`)
* `app-souris3dbms-mfc/` : Application complète Visual C++ 6.0 MFC (`.dsw`, `.dsp`, vues, dialogues, ressources)
* `docs/ARCHITECTURE.md` : Manuel d'architecture détaillé

## Licence
Distribué sous licence MIT (`LICENSE`).

## Diagramme d'architecture (Mermaid)

```mermaid
classDiagram
    direction TB

    namespace Core_Diamond {
        class TObj
        class TContenant
        class TContenu
        class TContSerial
        class TContGen
        class TRecip
        class TAtom
        class TMaillon
        class TCase
    }
    TObj <|-- TContenant : virtual
    TObj <|-- TContenu : virtual
    TContenu <|-- TContSerial
    TContenu <|-- TContGen
    TContenant <|-- TRecip
    TContSerial <|-- TRecip
    TRecip <|-- TAtom
    TRecip <|-- TMaillon
    TRecip <|-- TCase

    namespace Containers_Trees {
        class TCtn
        class TLstS
        class TList
        class TArrO
        class TGenTree
        class TABTree
        class TGBTree
        class TNode
        class TBinNode
        class TQuadNode
        class TABNode
        class TLeaf
        class TBTree
    }
    TCtn <|-- TLstS
    TCtn <|-- TList
    TCtn <|-- TArrO
    TCtn <|-- TGenTree
    TGenTree <|-- TABTree
    TGenTree <|-- TGBTree
    TAtom <|-- TNode
    TNode <|-- TBinNode
    TBinNode <|-- TQuadNode
    TBinNode <|-- TBTree
    TQuadNode <|-- TABNode
    TQuadNode <|-- TLeaf

    namespace Math_Graphs {
        class TMatrice
        class TVect
        class TSysCoo
        class TGraphe
        class TGraphNode
        class TGraphArc
        class TGraphGeoNode
        class TGraphGeoArc
    }
    TContSerial <|-- TMatrice
    TMatrice <|-- TVect
    TContSerial <|-- TSysCoo
    TContSerial <|-- TGraphe
    TContSerial <|-- TGraphNode
    TContSerial <|-- TGraphArc
    TGraphNode <|-- TGraphGeoNode
    TGraphArc <|-- TGraphGeoArc

    namespace OCI_ETL_Parser {
        class TObjDB
        class TConnection
        class TCursor
        class TTypCol
        class TBindVar
        class TFichier
        class TObjRDBMS
        class TLectG
        class TLectF
        class TLectB
        class TSynchro
        class TProcess
        class TGrammaire
        class TStmt
    }
    TContenu <|-- TObjDB
    TObjDB <|-- TConnection
    TObjDB <|-- TCursor
    TObjDB <|-- TTypCol
    TObjDB <|-- TBindVar
    TObjDB <|-- TFichier
    TObjDB <|-- TObjRDBMS
    TObjDB <|-- TSynchro
    TLectG <|-- TLectF
    TFichier <|-- TLectF
    TLectG <|-- TLectB
    TCursor <|-- TLectB
    TConnection ..> TCursor : friend
    TContGen <|-- TProcess
    TContGen <|-- TGrammaire
    TContGen <|-- TStmt

    namespace Graphics_3D {
        class TCameraG
        class TCameraO
        class TCameraP
        class TCamFish
        class TObjGraph
        class TPolyGon
        class TPolyLine
        class TPolyEdre
        class TCircle
    }
    TSysCoo <|-- TCameraG
    TCameraG <|-- TCameraO
    TCameraG <|-- TCameraP
    TCameraO <|-- TCamFish
    TContenu <|-- TObjGraph
    TObjGraph <|-- TPolyGon
    TObjGraph <|-- TPolyLine
    TObjGraph <|-- TPolyEdre
    TObjGraph <|-- TCircle
```

## Portage Linux x86_64 & Pont Oracle 23ai Pro*C (`linux-compat/`)

Le moteur C++ historique (1998–2008, Visual C++ 6.0 / OCI7) a été porté sous Linux (`gcc`/`g++` C++14) et connecté à **Oracle Database 23ai Free** :

* **Contournement du blocage OCI7 (`ORA-03154`)** : Oracle 23ai refusant côté serveur le protocole historique OCI7 (`olog`), le lecteur polymorphe **`TLectNoyau : public TLectG`** (`linux-compat/noyau_bridge.h/.cpp` + `noyau_bridge_c.c`) délègue le transport réseau et le *Array Fetch* (`MAXARRAY = 12 000`) à la bibliothèque partagée Pro*C / OCI8+ **`libnoyau.so`** (`libnoyau-dso-etl`), tout en conservant intact le moteur objet C++ (`TLectG::LoadTable`, `TMemTable`, `TLineVoid`, `TLineObj`, `TGBTree`).
* **Benchmarks mesurés sur `BENCH_DATA` (50 000 lignes Oracle 23ai Free, connexion incluse + 2 index AVL `TGBTree`)** :
  * Mode **`MEMVOID`** (`TLineVoid`, pseudo-structures `void**`) : **389,62 ms** (~128 330 lignes/s)
  * Mode **`MEMOBJE`** (`TLineObj`, objets `TReel` & `TString`) : **536,42 ms** (~93 210 lignes/s, +41,73 Mo RSS)
  * Recherche indexée **`TMemTable::FindLine`** par nom de colonne : **10,15 ms**

## Aperçu Visuel (Portage Linux / wxWidgets)

L'exécutable `souris3dbms_gui` permet de basculer à chaud entre 4 représentations graphiques natives du moteur C++ :

| Moteur 3D & Caméras (`[1]`) | Arbre AVL Équilibré `TGBTree` (`[2]`) |
| :---: | :---: |
| ![Cube 3D](docs/preview_3d.png) | ![Arbre AVL](docs/preview_avl.png) |

| Graphe Géographique `TGraphe` (`[3]`) | Arbre `(2,4)` à Balises `TABTree` (`[4]`) |
| :---: | :---: |
| ![Graphe Géographique](docs/preview_graph.png) | ![Arbre (2,4)](docs/preview_abtree.png) |

### Raccourcis & Contrôles Interactifs
- **`[1]` / `[2]` / `[3]` / `[4]`** : Basculer entre Cube 3D, Arbre AVL, Graphe Géographique et Arbre `(2,4)`
- **`[Espace]` ou `[+]`** : Insérer une clé aléatoire en direct dans l'arbre actif (AVL ou `(2,4)`)
- **`[O]` / `[P]` / `[F]`** : Caméra Orthogonale, Perspective ou Fisheye (Scène 3D)
- **`[C]` / `[R]` / `[B]`** : Paramètres caméra, réinitialisation du zoom, benchmark 3D (1000 frames)
- **Clic droit** : Menu contextuel complet | **Molette** : Zoom dynamique | **Clic gauche + glisser** : Rotation 3D
