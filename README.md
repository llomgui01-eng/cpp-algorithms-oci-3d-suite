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

## Portage Linux & Benchmarks Oracle 23ai (`linux-compat/`)
* **Couche de compatibilité (`linux-compat/`)** : émulation des types Win32/MFC (`stdafx.h`, `oci_stubs.cpp`) et pont C/C++ vers le moteur Pro*C / OCI8+ **`libnoyau.so`** (`noyau_bridge.h/.cpp`, `noyau_bridge_c.c`) permettant d'interroger **Oracle Database 23ai Free** malgré l'abandon côté serveur d'OCI7 (`ORA-03154`).
* **Performances mesurées sur `BENCH_DATA` (50 000 lignes Oracle 23ai)** :
  * Extraction Pro*C + instanciation C++ : **257,97 ms** (~193 821 lignes/s)
  * Indexation AVL (`TGBTree`, 50 000 clés) : **42,10 ms**
  * Chargement matriciel (`TMatrice` 50 000 × 2) : **2,82 ms**
