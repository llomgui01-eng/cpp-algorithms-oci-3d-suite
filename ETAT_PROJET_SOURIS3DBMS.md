# ETAT_PROJET_SOURIS3DBMS.md — Point de restauration (2026-12-25)

## 1. Dépôts & Environnement (`mint-dev` — Linux Mint 22.3 x86_64)
- **Dépôt C++** : `~/cpp-algorithms-oci-3d-suite`, branche active **`linux-debug`** (branche `main` intacte).
- **Dépôt C / Pro*C** : `~/libnoyau-dso-etl` (`build/libnoyau.so` validée sur Oracle 23ai Free `FREEPDB1`).
- **Oracle 23ai Free** : conteneur Podman `oracle-free` (`dso_test/DsoTest123@//localhost:1521/FREEPDB1`, table `BENCH_DATA` 50 000 lignes).
- **Règles de travail** : tutoiement, réponses courtes et lisibles (tablette Android via xRDP), une petite étape à la fois, sauvegarde Git à chaque palier.

## 2. Résultats validés
1. **Suite unitaire C++ (`./build/souris3dbms_debug` — 15/15 PASS)** : `Core_Diamond`, `Containers`, `Math_Graphs`, `Trees_AVL` (500k), `Trees_AB` (500k), `CompositeKey`, `Graphics_3D` (300k), `Stats_Matrix` (OLS 20k×25), `SIG_Network` (Dijkstra), `ETL_Parser` (`Meta.txt`), `ETL_Memory`.
2. **Pont Oracle 23ai Pro*C (`./build/souris3dbms_oracle_bench` — PASS)** :
   - Extraction `BENCH_DATA` via `libnoyau.so` (`NoyauBridge::FetchBenchData`) : **50 000 lignes en 257,97 ms** (~193 821 lignes/s, connexion incluse).
   - Indexation `TGBTree` (AVL) : **50 000 clés en 42,10 ms**.
   - Chargement `TMatrice` (50 000 × 2) : **2,82 ms** (`Somme montants = 249463750.00`).

## 3. Prochaines étapes au choix
1. Pousser la branche `linux-debug` sur GitHub (`git push -u origin linux-debug`) ou fusionner vers `main`.
2. Trier, nettoyer et publier sur GitHub les autres archives de `~/` (Java, Business Objects SDK, programmes industriels).
