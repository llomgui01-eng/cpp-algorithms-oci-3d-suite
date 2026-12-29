# Journal de Session — Portage Graphique Linux / wxWidgets (Souris3DBMS)

## 1. Pont de compatibilité MFC GDI -> wxWidgets (`linux-compat/stdafx.h`)
- Implémentation de `CDC`, `CPen`, `CBrush`, `CRect`, `CPoint` sur `wxDC`.
- Normalisation des coordonnées (`std::min`, `abs`) pour `Rectangle`, `RoundRect` et `Ellipse` afin de gérer l'inversion verticale de l'axe Y de `TDocCoo` sous GTK/Cairo.
- Adaptation de `TDocCoo::TextInRect` (`graphics-3d-engine/igraph.cpp`) et `CDC::DrawText` avec calcul dynamique de la hauteur/largeur de police `wxFont` selon le facteur de zoom courant.

## 2. Scènes interactives intégrées (`main_gui.cpp`)
- **Scène 1 (`[1]`) — Moteur 3D & Caméras** : Polyèdre `TPolyEdre` et repère 3D (`TPolyLine`), rotation interactive à la souris/clavier, caméras Orthogonale (`TCameraO`), Perspective (`TCameraP`) et Fisheye (`TCamFish`), boîte de dialogue de paramètres et benchmark 1000 frames.
- **Scène 2 (`[2]`) — Arbre AVL (`TGBTree::Draw`)** : Rendu récursif des nœuds équilibrés, pastilles vertes, liaisons parent-enfant et insertion dynamique (`[Espace]` / `[+]`).
- **Scène 3 (`[3]`) — Graphe Géographique (`TGraphe`)** : Implémentation de `TGraphGraphicNode::Draw` (hubs à double anneau, relais, capteurs) et `TGraphGraphicArc::Draw` (dorsales et polylignes pondérées).
- **Scène 4 (`[4]`) — Arbre `(a,b)` (`TABTree::Draw`)** : Rendu complet d'origine avec cadre englobant, conteneurs de nœuds (`TABNode`), balises internes (`TBalise`), feuilles triées (`TLeaf`) et éclatement dynamique (`SplitNode`) lors de l'insertion de clés `TLong`.

## 3. Export Offscreen
- Option CLI `--export-screenshots` générant automatiquement les aperçus PNG dans `docs/`.
