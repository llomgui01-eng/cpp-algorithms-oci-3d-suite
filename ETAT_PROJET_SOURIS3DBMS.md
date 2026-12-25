# ETAT_PROJET_SOURIS3DBMS.md — Point de restauration (2026-12-25)

## 1. Dépôts & Environnement (`mint-dev` — Linux Mint 22.3 x86_64)
- **Dépôt C++** : `~/cpp-algorithms-oci-3d-suite` (`https://github.com`), branches **`main`** et **`linux-debug`** synchronisées et poussées sur GitHub.
- **Dépôt C / Pro*C** : `~/libnoyau-dso-etl` (`build/libnoyau.so` validée sur Oracle 23ai Free `FREEPDB1`).
- **Oracle 23ai Free** : conteneur Podman `oracle-free` (`dso_test/DsoTest123@//localhost:1521/FREEPDB1`, table `BENCH_DATA` 50 000 lignes).
- **Règles de travail** : tutoiement, réponses courtes et lisibles (tablette Android via xRDP), une petite étape à la fois, sauvegarde Git à chaque palier.

## 2. Résultats validés
1. **Suite unitaire C++ (`./build/souris3dbms_debug` — 15/15 PASS)** : `Core_Diamond`, `Containers`, `Math_Graphs`, `Trees_AVL` (500k), `Trees_AB` (500k), `CompositeKey`, `Graphics_3D` (300k), `Stats_Matrix` (OLS 20k×25), `SIG_Network` (Dijkstra), `ETL_Parser` (`Meta.txt`), `ETL_Memory`.
2. **Pont générique Oracle 23ai Pro*C -> Objets C++ (`./build/souris3dbms_oracle_bench` — PASS)** :
   - Curseur polymorphe **`TLectNoyau : public TLectG`** (`linux-compat/noyau_bridge.h/.cpp` + `noyau_bridge_c.c`) : découverte dynamique du schéma `FmtI` (`ID_LIGNE`, `CODE_CAT`, `LIBELLE`, `MONTANT`).
   - **Comparatif `MEMVOID` vs `MEMOBJE`** (50 000 lignes + 2 index AVL `TGBTree`, connexion Oracle incluse) :
     - Mode `MEMVOID` (`TLineVoid`) : **389,62 ms** (~128 330 lignes/s).
     - Mode `MEMOBJE` (`TLineObj` avec `TReel`/`TString`) : **536,42 ms** (~93 210 lignes/s, +41,73 Mo RSS).
   - Requête **`TMemTable::FindLine(FALSE, 1, "ID_LIGNE", &target_id)`** : ligne `42424` (`CAT_4 | Enregistrement technique numero 42424 | montant=6056.40`) extraite en **10,15 ms**.

## 3. Prochaine étape
- Trier, nettoyer et publier sur GitHub les autres archives de `~/` (Java, Business Objects SDK, programmes industriels).
