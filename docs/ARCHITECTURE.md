# Architecture Technique Détaillée — cpp-algorithms-oci-3d-suite

## 1. Hiérarchie Fondamentale en Diamant (core-structures/Classb.h)
* **Racine commune `TObj`** héritée virtuellement par `TContenant` et `TContenu`.
* **Conteneurs imbricables (`TRecip`, `TCtn`)** : héritage multiple `TContenant` + `TContSerial` permettant d'imbriquer listes (`TLstS`), piles (`TPile`), files (`TFile`), tableaux (`TArrO`) et arbres (`TGenTree`).
* **Sérialisation binaire (`TContSerial`)** : persistance intégrée pour `TLong`, `TReel`, `TString`, `TMatrice`, `TSysCoo`, `TGraphe`, `TKeyObj` et `TCompositeKey`.

## 2. Structures d'Arbres (TBTree, TGBTree, TABTree)
* **TBTree** : arbre binaire de recherche (`TNode`, `TBinNode`).
* **TGBTree** : arbre équilibré AVL par rotations simples et doubles (`fg`, `fd`).
* **TABTree** : arbre (a,b) généralisé multi-niveaux (`TList *Levels`, `TABNode`, `TBalise`, `TLeaf`) avec calcul automatique de positionnement graphique (`tf`, `deltaX`, `deltaY`).

## 3. Calcul Matriciel & Graphes (TMatrice, TVect, TGraphe)
* **TMatrice / TVect** : allocation 2D dynamique, codes d'erreur dédiés (`MATOK`, `ISNOTCARR`, `ISNOTINVE`), transposition, déterminant, inversion par pivot de Gauss et transformations (`AXX`, `AXY`, `AXZ`).
* **TGraphe** : séparation en 3 couches — topologique (`TGraphNode`, `TGraphArc`), géométrique (`TGraphGeoNode`, `TGraphGeoArc`) et graphique (`TGraphGraphicNode`, `TGraphGraphicArc`).

## 4. Moteur Oracle OCI & ETL C++ (oci-rdbms-engine/applirdbms.h)
* **TConnection & TObjRDBMS** : sessions multiples OCI (77 codes `cda.ft`) et chiffrement du mot de passe (`EnCrypt`).
* **TCursor, TBindVar & TTypCol** : analyse SQL (`OPARSE`), liaison typée et array fetch.
* **TMemTable & TMemIndex** : tables et index équilibrés en mémoire pour les jointures RAM.
* **TLectG, TLectF, TLectB & TSynchro** : lecture unifiée de fichiers (`TLectF`) et de curseurs Oracle (`TLectB`) par double héritage, avec tri-fusion et ruptures hiérarchiques (`UTI_TRIPLET`, `UTI_EVNT`).

## 5. Compilateur & Caméras 3D (Process.h & igraph.h)
* **TProcess & TGrammaire** : compilation en arbres syntaxiques précompilés (`TStmt`, `TStmtI`, `TStmtM`).
* **TSysCoo, TDocCoo & TCameraG** : changements de repères ND et projections orthogonale (`TCameraO`), perspective (`TCameraP`) et fisheye (`TCamFish`), avec primitives `TPolyGon`, `TPolyLine`, `TPolyEdre` et `TCircle`.
