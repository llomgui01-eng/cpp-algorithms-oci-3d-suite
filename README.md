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
graph TD
    TObj[TObj : Racine commune] -->|virtual| TContenant[TContenant : Conteneur]
    TObj -->|virtual| TContenu[TContenu : Élément polymorphe]
    TContenu --> TContSerial[TContSerial : Sérialisation binaire]
    TContenant --> TRecip[TRecip / TCtn : Conteneurs imbricables]
    TContSerial --> TRecip
    TRecip --> TLstS[TLstS / TPile / TFile]
    TRecip --> TGenTree[TGenTree : TABTree & TGBTree]
    TContSerial --> TMatrice[TMatrice & TVect]
    TContSerial --> TGraphe[TGraphe : Topologie & Géométrie 3D]
    TContSerial --> TSysCoo[TSysCoo & TCameraG : O / P / Fish]
```
