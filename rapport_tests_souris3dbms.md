# Rapport de Banc d'Essai Mecanique — Souris3DBMS (500k)

| Statut | Categorie | Test | Duree | Details |
|---|---|---|---|---|
| **PASS** | Core_Diamond | Heritage virtuel TObj/TRecip | 0.00 ms | Adresses alignees |
| **PASS** | Containers | TList, TPile, TFile (10 000) | 9.14 ms | FIFO/LIFO/Liste ok |
| **PASS** | Math_Graphs | TMatrice Inverse & M * M^-1 = I | 0.00 ms | Identite 3x3 validee |
| **PASS** | Math_Graphs | TGraphe Topologie (Noeuds/Arcs) | 0.03 ms | 2 arcs orientes |
| **PASS** | Trees_AVL | TGBTree Insertions (500 000) | 586.33 ms | 500k cles AVL |
| **PASS** | Trees_AVL | TGBTree Recherches (20 000) | 6.68 ms | 100% trouvees |
| **PASS** | Trees_AB | TABTree(3,6) Insertions (500 000) | 1484.97 ms | 500k cles (a,b) |
| **PASS** | Trees_AB | TABTree(3,6) GetWhere (20 000) | 58.48 ms | 100% trouvees |
| **PASS** | CompositeKey | TGBTree + TCompositeKey (5 000) | 13.08 ms | Tri composite ASC/DESC |
| **PASS** | Graphics_3D | Projections 3D (300 000 appels) | 29.55 ms | Ortho + Persp + Fisheye |
| **PASS** | Stats_Matrix | Regression OLS 20 000x25 (X'X)^-1 X'Y | 100.33 ms | Precision < 1e-9 |
| **PASS** | Stats_Matrix | Sondage Inertie (X'X)^-1 * X'X = I (25x25) | 119.48 ms | Orthogonalite I25 ok |
| **PASS** | SIG_Network | Reseau 900 noeuds / 3 480 arcs + Dijkstra | 33.89 ms | Rocade optimale (23 200) |
| **PASS** | ETL_Parser | TProcess Dictionnaires lexicaux AVL | 5.16 ms | Mots-cles/Operateurs charges |
| **PASS** | ETL_Memory | RTrim/LTrim + TMemTable init | 0.02 ms | Buffer & Table memoire ok |
