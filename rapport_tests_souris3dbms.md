# Rapport de Banc d'Essai Mecanique — Souris3DBMS (500k)

| Statut | Categorie | Test | Duree | Details |
|---|---|---|---|---|
| **PASS** | Core_Diamond | Heritage virtuel TObj/TRecip | 0.00 ms | Adresses alignees |
| **PASS** | Containers | TList, TPile, TFile (10 000) | 10.48 ms | FIFO/LIFO/Liste ok |
| **PASS** | Math_Graphs | TMatrice Inverse & M * M^-1 = I | 0.01 ms | Identite 3x3 validee |
| **PASS** | Math_Graphs | TGraphe Topologie (Noeuds/Arcs) | 0.04 ms | 2 arcs orientes |
| **PASS** | Trees_AVL | TGBTree Insertions (500 000) | 1015.18 ms | 500k cles AVL |
| **PASS** | Trees_AVL | TGBTree Recherches (20 000) | 7.54 ms | 100% trouvees |
| **PASS** | Trees_AB | TABTree(3,6) Insertions (500 000) | 2397.27 ms | 500k cles (a,b) |
| **PASS** | Trees_AB | TABTree(3,6) GetWhere (20 000) | 104.51 ms | 100% trouvees |
| **PASS** | CompositeKey | TGBTree + TCompositeKey (5 000) | 23.86 ms | Tri composite ASC/DESC |
| **PASS** | Graphics_3D | Projections 3D (300 000 appels) | 29.57 ms | Ortho + Persp + Fisheye |
