# POINT DE RESTAURATION — PROJET SOURIS3DBMS (Linux Mint / C++ / wxWidgets / Oracle 23ai)

## 1. Contexte & Préférences
- **Machine :** Linux Mint (`maint@mint-dev`), travail depuis une tablette (réponses courtes, lisibles, étape par étape).
- **Ton :** Tutoiement direct et technique.
- **Dépôt GitHub :** `https://github.com` (code 100% libre).

## 2. État des branches et cibles validées
- **Branche `linux-debug` :**
  - `souris3dbms_debug` : 15/15 tests unitaires validés (arbres AVL `TGBTree`, B-arbres `TABTree`, clés composites, matrices OLS, graphes SIG `TGraphe`, projections 3D, table mémoire `TMemTable`).
  - `souris3dbms_oracle_bench` : pont Pro*C (`libnoyau.so`) validé vers Oracle 23ai Free (128 330 lignes/s).
  - *Décision d'architecture :* Garder le traitement SGBD dans la lib partagée C/Pro*C (`libnoyau.so`) et recentrer le dépôt C++ sur l'algorithmique, le moteur en mémoire et la 2D/3D (archiver les anciens appels OCI v7 de `Applirdbms.cpp` vers `legacy/` ultérieurement).
- **Branche `linux-gui` (active) :**
  - Installation de `libwxgtk3.2-dev` effectuée.
  - Pont graphique `CDC` -> `wxDC` implémenté dans `linux-compat/stdafx.h` sous `#ifdef USE_WX_GUI` (sans impacter les cibles console).
  - `main_gui.cpp` + cible CMake `souris3dbms_gui` validés :
    - Affichage temps réel d'un cube 3D (`TPolyEdre` / `TPolyGon`) et d'axes SCU (`TPolyLine`) via `TDocCoo`.
    - Rotation 3D interactive à la souris (clic gauche) et aux flèches directionnelles.
    - Zoom progressif à la molette (`TDocCoo::Scale` multiplicatif).
    - Menu contextuel clic droit + touches `F1`/`F2`/`F3` pour basculer entre `TCameraO` (Orthogonale), `TCameraP` (Perspective) et `TCamFish` (Fisheye).
    - Boîte de dialogue `CameraDialog` (`F4` ou clic droit) pour régler focale, rayon fisheye et échelle.

## 3. Prochaines étapes prévues
1. **Diversifier les objets graphiques dans `souris3dbms_gui` :**
   - Explorer et afficher les représentations graphiques natives des **arbres AVL (`TGBTree`)**.
   - Représenter différents types de **nœuds et arcs (`TGraphNode`, `TGraphArc`)** et **graphes géographiques (`TGraphe`)**.
   - Tester la machine à états interactive **`TCmd`** (`command.h` : `PolyLigneCmd`, `CircleCmd`).
2. **Nettoyage & Tri des archives `~/` :**
   - Isoler les anciens appels OCI v7 dans `legacy/`.
   - Trier et publier les autres archives de `~/` (Java, Business Objects SDK, programmes industriels).
