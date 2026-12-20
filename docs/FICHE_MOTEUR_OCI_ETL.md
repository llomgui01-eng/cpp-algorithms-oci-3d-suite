# Fiche Technique — Moteur Oracle OCI & ETL Orienté Objet (`applirdbms`)

## 1. Encapsulation Oracle Call Interface (`TConnection`, `TCursor`, `TBindVar`)
* Prise en charge des **77 codes de fonctions OCI** (`cda.ft`).
* Gestion multi-sessions avec chiffrement en mémoire du mot de passe (`EnCrypt`).
* Liaison dynamique typée des variables d'entrée/sortie (`ORA_INT`, `ORA_STR`, dates, flottants) et lecture par blocs (*array fetch*).

## 2. Référentiels en Mémoire (`TMemTable`, `TMemIndex`)
* Chargement de tables Oracle en RAM et indexation rapide par arbres équilibrés pour les jointures sans aller-retour réseau.

## 3. Pipeline ETL Polymorphe (`TLectG`, `TLectF`, `TLectB`, `TSynchro`)
* **Double héritage** : `TLectF` (fichiers plats) et `TLectB` (curseurs Oracle) partagent l'interface abstraite `TLectG`.
* **Synchronisation & Ruptures** : `TSynchro` orchestre le tri-fusion multi-flux et déclenche les callbacks métiers sur ruptures hiérarchiques (`UTI_TRIPLET`, `UTI_EVNT`).
