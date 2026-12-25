# ETAT_PROJET_SOURIS3DBMS.md — Point de restauration (2026-12-25)

## 1. Dépôts & Environnement (`mint-dev` — Linux Mint 22.3 x86_64)
- **Dépôt C++** : `~/cpp-algorithms-oci-3d-suite` (`https://github.com`), branche active **`linux-debug`** (branche `main` intacte).
- **Dépôt C / Pro*C** : `~/libnoyau-dso-etl` (`build/libnoyau.so` validée sur Oracle 23ai Free `FREEPDB1`, 50 000 lignes lues en 0,018 s soit ~2,8 M lignes/s).
- **Oracle 23ai Free** : conteneur Podman `oracle-free` (`dso_test/DsoTest123@//localhost:1521/FREEPDB1`, table `BENCH_DATA` 50 000 lignes).
- **Règles de travail** : tutoiement, réponses courtes et lisibles (tablette Android via xRDP), une petite étape à la fois, sauvegarde Git à chaque palier.

## 2. Résultats validés sur le moteur C++ (`./build/souris3dbms_debug` — 15/15 PASS)
- `Core_Diamond` : Héritage virtuel `TObj`/`TRecip` (`0.00 ms`)
- `Containers` : `TList`, `TPile`, `TFile` x 10 000 (`9.14 ms`)
- `Math_Graphs` : Inversion `TMatrice` `M * M^-1 = I` (`0.00 ms`) + `TGraphe` (`0.03 ms`)
- `Trees_AVL` : `TGBTree` 500 000 insertions (`586.33 ms`) + 20 000 recherches (`6.68 ms`)
- `Trees_AB` : `TABTree(3,6)` 500 000 insertions (`1484.97 ms`) + 20 000 `GetWhere` (`58.48 ms`)
- `CompositeKey` : `TGBTree` + `TCompositeKey` tri composite ASC/DESC 5 000 clés (`11.22 ms`)
- `Graphics_3D` : Projections 3D Ortho + Persp + Fisheye 300 000 appels (`29.55 ms`)
- `Stats_Matrix` : Régression OLS `20 000 x 25` `(X'X)^-1 X'Y` (`100.33 ms`, précision `< 1e-9`) + Sondage inertie `(X'X)^-1 * X'X = I25` (`119.48 ms`)
- `SIG_Network` : Réseau routier `30 x 30` (`900 noeuds / 3 480 arcs` `TGraphGeoNode`/`TGraphGeoArc`/`ComputeLength()`) + Dijkstra rocade optimale (`33.89 ms`)
- `ETL_Parser` : `TProcess` chargement de la grammaire `./app-souris3dbms-mfc/Meta.txt` dans les dictionnaires AVL (`5.16 ms`)
- `ETL_Memory` : `RTrim`/`LTrim` + `TMemTable` (`0.02 ms`)

## 3. Découverte technique OCI7 vs Oracle 23ai & Prochaine étape
- Le test direct `./build/souris3dbms_oracle_bench` lié à `/opt/oracle/instantclient_21_15/libclntsh.so` a traversé le réseau TNS jusqu'à Oracle 23ai et retourné `ORA-03154` (`status=-3154`) : Oracle Database 23ai bloque côté serveur le handshake antique **OCI7 (`olog`)** des années 1990, alors que **OCI8+ / Pro*C (`libnoyau.so`)** fonctionne nativement à ~2,8 M lignes/s.
- **Prochaines étapes au choix** :
  1. Relier `libnoyau.so` (`linux-compat/noyau_bridge.h`) à `Souris3DBMS` pour extraire les 50 000 lignes de `BENCH_DATA` (Oracle 23ai) vers `TGBTree` / `TMemTable` / `TMatrice` et mettre à jour `docs/ARCHITECTURE.md` et `README.md`.
  2. Trier, nettoyer et publier sur GitHub les autres archives de `~/` (Java, Business Objects SDK, programmes industriels).
