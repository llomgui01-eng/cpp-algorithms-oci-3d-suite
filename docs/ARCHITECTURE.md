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
