# Fiche Technique — Arbres Équilibrés AVL (`TGBTree`) & Arbres $(a,b)$ (`TABTree`)

## 1. Indexation Polymorphe (`TKeyObj` & `TCompositeKey`)
* Toutes les clés dérivent de `TContSerial`, garantissant la comparaison polymorphique (`<`, `>`, `==`) et la persistance binaire.
* `TCompositeKey` permet des clés multi-critères ordonnées.

## 2. Arbres AVL (`TGBTree` & `TBinNode`)
* Maintien strict du facteur d'équilibre $\in \{-1, 0, +1\}$ à chaque insertion ou suppression.
* Rééquilibrage en $O(\log n)$ via rotations simples et doubles (`fg`, `fd`).

## 3. Arbres $(a,b)$ Généralisés (`TABTree`, `TABNode`, `TBalise`, `TLeaf`)
* Paramétrés par $(a, b)$ avec $2 \le a \le \lfloor(b+1)/2\rfloor$, généralisant les arbres B et 2-3-4.
* Organisation par niveaux (`TList *Levels`) avec gestion automatique des éclatements (*splits*) et fusions (*merges*).
* **Rendu graphique intégré** : calcul automatique des largeurs de sous-arbres (`tf`) et décalages (`deltaX`, `deltaY`) pour l'affichage interactif.
