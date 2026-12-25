# Architecture Complète — Souris3DBMS & Moteur ETL/OCI (C++)

## Diagramme des Classes (Hiérarchie Réelle)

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

* **Contournement du blocage OCI7 (`ORA-03154`)** : Oracle 23ai refusant côté serveur le protocole historique OCI7 (`olog`), la couche `linux-compat/noyau_bridge.h/.cpp` et `noyau_bridge_c.c` délègue le transport réseau et le *Array Fetch* (`MAXARRAY = 12 000`) à la bibliothèque partagée Pro*C / OCI8+ **`libnoyau.so`** (`libnoyau-dso-etl`).
* **Benchmarks mesurés (Linux Mint 22.3 x86_64 — Oracle 23ai Free `FREEPDB1`)** :
  * Extraction Pro*C (`BENCH_DATA`, 50 000 lignes, connexion incluse) : **257,97 ms** (~193 821 lignes/s)
  * Indexation dans l'arbre équilibré `TGBTree` (AVL, 50 000 clés) : **42,10 ms**
  * Chargement vectoriel dans `TMatrice` (50 000 × 2) : **2,82 ms**
