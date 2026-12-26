# 📝 TODO — Tâches Courantes, Urgentes & Maintenance Opérationnelle

> **Projet :** BentoPack Studio  
> **Dernière mise à jour :** 2026-12-25  
> **Règle de séparation :** Ce fichier rassemble les finitions immédiates, corrections d'audit, hygiène de code, ergonomie et maintenance continue des travaux en cours. Pour la vision stratégique et les grandes fonctionnalités à venir (Stores, M12 Sur-animation, etc.), consulter impérativement [**`ROADMAP.md`**](ROADMAP.md).

---

## 🛠️ 0. Audit Technique Pré-Release 1.0.0 — Corrections Planifiées

> Établi suite à l'analyse du dépôt au commit `3ec939e` (`version.cmake` = `1.0.0`).

### P0 — Sécurité & Intégrité des données (`.bento` / JSON)

- [x] **Corriger la vulnérabilité Zip-Slip & borner l'extraction ZIP dans `SessionManager::unpackZip()`** *(commit `5e6685d`)*
  - **Fichier :** [sessionmanager.cpp](BentoPack/src/project/sessionmanager.cpp#L397-L437)
  - **Constat :** Après retrait du préfixe `bento/` ou `ssp/`, `normalizedPath` est passé directement à `QDir(destDir).filePath(normalizedPath)` sans vérifier les segments `..`, les chemins absolus (ou lettre de lecteur Windows), ni l'appartenance canonique au répertoire `destDir`. De plus, `mz_zip_reader_extract_to_heap` n'a aucun plafond de taille (risque *ZIP bomb*).
  - **Action réalisée :** Validation stricte `resolveSafeSubPath`, plafonds (50 000 entrées, 512 Mio/fichier, 1 Gio/archive), vérification des écritures, et tests de régression dans `test_concurrency_and_security`. *(Note : vérifier la gestion des chemins UTF-8 non-ASCII sous Windows si besoin.)*

- [x] **Bloquer la traversée de chemin en lecture sur `atlas.file` dans `ProjectManager::deserializeJsonToDocument()`** *(commit `5e6685d`)*
  - **Fichier :** [projectmanager.cpp](BentoPack/src/project/projectmanager.cpp#L271-L295)
  - **Action réalisée :** Validation `resolveSafeSessionAssetPath` sur `atlas.file` (et sur les chemins `auxiliary_maps` / `image_file`) + tests dans `test_concurrency_and_security`.

- [x] **Rendre `SessionManager::saveSessionToBento()` réellement atomique (éviter toute perte de projet)** *(commit `d689c45`)*
  - **Fichier :** [sessionmanager.cpp](BentoPack/src/project/sessionmanager.cpp#L473-L485)
  - **Action réalisée :** `::rename()` atomique sur POSIX ; remplacement avec sauvegarde `.bak` et rollback sur Windows ; test d'échec d'écrasement (répertoire bloquant) dans `test_project`.

- [x] **Persister les cartes d'éclairage M21 (`m_auxiliaryFrames`) dans `.bento`** *(commit `a3b78d0`)*
  - **Fichier :** [projectmanager.cpp](BentoPack/src/project/projectmanager.cpp#L34-L505)
  - **Action réalisée :** Sauvegarde PNG sans perte dans `assets/material_maps/<type>/frame_<n>.png`, indexation dans `auxiliary_maps`, nettoyage des répertoires obsolètes et test aller-retour dans `test_project`.

- [x] **Nettoyer la condition dupliquée dans `ProjectManager::deserializeJsonToDocument()`** *(commit `5e6685d`)*
  - **Fichier :** [projectmanager.cpp](BentoPack/src/project/projectmanager.cpp#L250)
  - **Action réalisée :** Simplifié en une seule condition `format != QStringLiteral("BentoPackProject")`.

### P1 — Release 1.0.0, CI/CD, Packaging & Hygiène Git

- [x] **Corriger `.github/workflows/release.yml`** *(commit `4c1aea8`)*
  - **Action réalisée :** `package_all_addons` + upload depuis `build/addons/dist/`, ajout de `qt6-image-formats-plugins` (Linux) et `devel:libwebp` (Haiku), suppression du `elif` dupliqué, échec explicite si aucune AppImage n'est produite (`ci.yml` et `release.yml`), tag fallback aligné sur `1.0.0`.

- [x] **Aligner les versions sur `1.0.0`** *(commit `58e80ab` + docs)*
  - **Action réalisée :** `addons/unity/package.json`, `addons/unreal/BentoPack.uplugin`, `release.yml` et `ROADMAP.md` alignés sur `1.0.0` (comme `version.cmake` et `addons/godot/plugin.cfg`).

- [x] **Compléter la copie des DLL de filtres sous Windows dans `tests/CMakeLists.txt`** *(commit `4c1aea8`)*
  - **Action réalisée :** Ajout de `filter_spritedetection`, `filter_normalgenerator`, `filter_emissivegenerator` pour `test_filters`.

- [x] **Protéger le dépôt contre l'ajout accidentel de ROMs commerciales** *(commit `58e80ab`)*
  - **Action réalisée :** Ajout des patterns `sample/*.smc`, `*.sfc`, `*.nes`, `*.gb`, `*.gbc`, `*.md`, `*.gen`, `*.sms`, `*.gg`, `*.neo` dans `.gitignore`. *(Les deux fichiers locaux existants dans `sample/` n'ont pas été supprimés du disque.)*

- [x] **Corriger les anomalies CMake** *(commit `d481a44`)*
  - **Correction d'audit :** dans [CMakeLists.txt](CMakeLists.txt#L11-L13), il s'agit de deux variables distinctes et intentionnelles (`CMAKE_IGNORE_PREFIX_PATH` et `CMAKE_IGNORE_PATH`), donc laissées intactes.
  - **Action réalisée :** `file(GLOB ... RELATIVE)` trié, déduplication de `supportedLocalesList` (`"zh"` unique), extension de `qt_add_translations` à `BentoPackWidgets` + `plugins/`, et ajout de `include/image/retrolinterhelper.h` dans `BentoPackCore_INCLUDE`.

### P2 — SIMD (`M14`), Grand Atlas & Qualité

- [x] **Corriger le contrat `src`/`dst` dans `SimdKernels` (`scalar` vs `avx2`)** *(commit `359798d`)*
  - **Action réalisée :** Copie des pixels inchangés/transparents quand `dst != src` dans `*_scalar`, contrat documenté dans `simd_kernels.h`, tests avec buffer sentinelle `0xDEADBEEF` dans `test_filters`.

- [ ] **Implémenter réellement les noyaux ARM NEON (reporté : pas de toolchain/matériel ARM64 local)**
  - **Fichier :** [simd_kernels_neon.cpp](BentoPack/src/simd/simd_kernels_neon.cpp#L30-L45)
  - **Action réalisée :** `CpuFeatures::simdArchitectureName()` et `ROADMAP.md` mis à jour honnêtement (`"Scalar (ARM NEON fallback pending)"`). Reste à implémenter et valider sur ARM64.

- [x] **Durcir la compilation et les cas limites AVX2** *(commit `359798d`)*
  - **Action réalisée :** Retrait de `-mavx2` / `#pragma GCC target("avx2")` globaux sur GCC/Clang ; scoping via `__attribute__((target("avx2")))` vérifié par `objdump` (`YMM outside *_avx2 functions: 0`) ; clamp de `maxDistSq` pour éviter l'overflow `INT_MAX + 1` (+ test). *(Le traitement 8 px/cycle dans `colorSwapRow_avx2` et `spillFactor != 1.0` restent des optimisations optionnelles.)*

- [x] **Ajuster `QImageReader::setAllocationLimit` pour les très grands atlas (8K / 16K)** *(commit `fbc3a75`)*
  - **Action réalisée :** `QImageReader::setAllocationLimit(2048)` configuré dans `BentoPack/src/main.cpp` et `BentoPack/src/cli/main_cli.cpp`.

- [x] **Auditer la portabilité / sécurité de `QProcess` dans `snes_dialog.cpp`** *(commit `7f09913`)*
  - **Action réalisée :** Vérification `isFile()` / `isExecutable()`, connexion `errorOccurred`, contrôle `waitForStarted(3000)` et fallback `kill()` après `terminate()`.

### P3 — i18n, Documentation & Cohérence Produit

- [x] **Compléter les 83 chaînes `unfinished` (+ 59 nouvellement détectées) dans les 16 catalogues `.ts` (et nettoyer `i18n.h`)** *(commit `325db4c`)*
  - **Action réalisée :** Synchronisation `lupdate6` complète (Core + Widgets + plugins), 23 traductions existantes réutilisées, 114 chaînes traduites sur les 16 locales, 20 placeholders `%1`/`%2` manquants corrigés dans `th_TH` et `vi_VN`, 1 792/1 792 entrées `finished` et `0 unfinished` compilées dans les 16 `.qm`.

- [x] **Mettre à jour `README.md` et `ROADMAP.md`** *(et laisser les décisions commerciales à l'utilisateur)*
  - **Action réalisée :** `README.md` (21 suites CTest, 12 filtres, 15 extracteurs, 16 langues) et `ROADMAP.md` (`1.0.0`, statut NEON) synchronisés.
  - [x] **Tarification intégrée retirée :** `BentoPack/res/pricing.json` et l'onglet Tarifs de `AboutDialog` ont été supprimés *(commit `d9f66d6`)* ; la gestion tarifaire se fait uniquement sur Steam et itch.io.
  - [ ] **Décision manuelle requise :** définir le prix sur Steam et itch.io, et archiver/mettre à jour `BUSINESS.md` (local, ignoré par Git).

### P4 — Refactoring & Optimisations Moyen Terme

- [x] **Optimiser le stockage des cels & la détection d'overlaps dans `ProjectManager`** *(commit `df46257`)*
  - **Action réalisée :** Cels externalisés en PNG binaires dans `assets/cels/f<frame>_c<idx>.png` (rétrocompatibilité Base64 `image_data` conservée), et remplacement du scan $O(N^2)$ par un sweep-line sur X en $O(N \log N)$.

- [ ] **Découper les fichiers monolithiques les plus volumineux (hors scope release 1.0.0)**
  - **Constats :** `pixeleditordialog.cpp` (6 555 lignes), `pixelcanvas.cpp` (3 724 lignes), `projectcontroller.cpp` (1 939 lignes), `mainwindow.cpp` (1 788 lignes), `settingsdialog.cpp` (1 731 lignes), `spritedocument.cpp` (1 529 lignes).
  - **Action attendue :** Extraire progressivement après la release 1.0.0.

---

## 🎨 1. Ergonomie UI & Graphisme (Priorité Immédiate)

- [x] **Remplacement des glyphes / emojis UTF-8 des outils dans le Pixel Editor :**
  - **Livrable :** Intégration des icônes PNG 512x512 dans `BentoPack/icons/` (Crayon, Gomme, Seau, Pipette, Sélection rectangulaire, Baguette magique, Flip H/V, Rotation 90°, Supprimer sélection, Undo/Redo).
  - Embarquement automatique dans le binaire via `qt6_add_resources`.
  - Inversion chromatique dynamique temps réel selon le thème clair/sombre de l'OS (`isSystemDarkMode`), avec génération multi-résolutions anti-crénelage pour écrans High-DPI et état checked contrasté.
- [x] **Harmonisation des bulles d'aide (Tooltips) :**
  - Vérifier que chaque bouton d'outil dans `PixelEditorDialog`, la timeline et le dock de calques dispose d'un tooltip descriptif avec rappel de son raccourci clavier.
- [x] **Feedback visuel sur les sélections d'outils :**
  - Vérifier l'état enfoncé (*checked state*) et le contraste des boutons d'outils maillage et dessin sous le thème sombre.
- [x] **Système modulaire de palettes de couleurs standardisées (`.gpl` / `.hex`) :**
  - Palettes extraites en fichiers indépendants au format standard GIMP/Aseprite (`.gpl`) dans `palettes/`.
  - Embarquement autonome via Qt Resource System (`palettes.qrc`), copie automatique dans le dossier `bin/` et packaging dans les livrables (`install.cmake`).
  - Scan automatique au démarrage dans le dossier de l'application et le dossier de configuration utilisateur (`%APPDATA%/BentoPack/palettes/`).
  - Suppression totale des enums redondants et mappings statiques (`mapIdToPreset`, `presetFileName`, `allPresets`) : seul `Standard` (36 couleurs) est conservé comme secours ultime, tout le reste est piloté dynamiquement par identifiant et métadonnées de fichiers.

---

## 🌐 2. Internationalisation & Localisation (Contrôle Continu i18n)

- [x] **Audit régulier des nouvelles chaînes dans `tr()` :**
  - Passer en revue les textes ajoutés récemment :
    - Panneau Maillage Intelligent CDT (Mode distance RGB, mode Sobel, seuils, couteau laser).
    - Checkboxes d'application ciblée (*« Appliquer à toutes les frames de l'animation »*).
    - Menu contextuel des filtres et typage déclaratif.
- [x] **Synchronisation et mise à jour des catalogues `.ts` :**
  - Exécuter périodiquement `lupdate` pour extraire les nouvelles chaînes :
    - `resources/translations/bentopack_fr.ts` (Français)
    - `resources/translations/bentopack_ja.ts` (Japonais)
    - `resources/translations/bentopack_en.ts` (Anglais)
    - ...
  - Compléter les traductions manquantes et vérifier l'absence d'encodages défectueux.
- [x] **Compilation binaire des traductions :**
  - Générer les fichiers `.qm` via `lrelease` et vérifier le basculement dynamique de langue à chaud dans les Préférences.

---

## 🧪 3. Tests de Robustesse & Corner Cases Immédiats

- [x] **Cas limites géométriques sur le maillage CDT :**
  - [x] Sprite vide ou monochrome 1x1 : vérifier que la détection de contour et CDT ne crashent pas et renvoient un quad minimal propre.
  - [x] Formes concaves avec trous intérieurs (îlots transparents) : vérifier que le rognage hors-frontière de Bowyer-Watson élimine bien les triangles internes sans trouer le contour extérieur.
  - [x] Suppression massive de sommets au couteau ou à la touche Suppr : s'assurer que le garde-fou ($> 3$ sommets de contour) reste inviolable.
- [x] **Pression mémoire sur animations longues :**
  - [x] Tester l'option *« Appliquer le maillage à toutes les frames »* sur une séquence de plus de 60 frames.
  - [x] Vérifier la consommation mémoire de `QUndoStack` et le temps de réponse de l'Undo/Redo après cette opération groupée.
- [x] **Revue des 16 suites de tests CTest :**
  - Maintenir un taux de passage strict de 100% sur l'ensemble de la suite (`ctest --output-on-failure`).

---

## 📖 4. Documentation Utilisateur & Développeur

- [x] **Guide Utilisateur ([`docs/USER_GUIDE.md`](file:///docs/USER_GUIDE.md)) :**
  - Ajouter un chapitre dédié au **Maillage Intelligent CDT & Anti-Overdraw** :
    - Comment utiliser la détection de crêtes (RGB vs Sobel).
    - Comment utiliser l'outil couteau laser pour découper les pliures d'animation.
    - Quand activer l'application automatique sur toutes les frames d'une animation.
- [x] **Guide Développeur ([`docs/DEVELOPER_GUIDE.md`](file:///docs/DEVELOPER_GUIDE.md)) :**
  - Documenter la signature et les contrats d'invariance de `Triangulator::generateSmartMesh()` et `Triangulator::triangulateCDT()`.
  - Documenter le format de stockage des `triangles` et `vertices` dans `SpriteBox` et l'injection dans les extracteurs moteurs.

---

## 🧹 5. Hygiène de Code & Maintenance Continue

- [x] **Contrôle des avertissements de compilation (Warnings) :**
  - Passer le build complet avec `-Wall -Wextra`, élimination des warnings de dépréciation Qt 6 (constructeurs `QDragEnterEvent`, `QDragMoveEvent`, `QMouseEvent`).
- [x] **Contrôle des fuites mémoires et RAII :**
  - S'assurer que les allocations de `QActionGroup`, `QMenu` dynamiques et buffers temporaires de triangulation sont correctement rattachées à leurs parents Qt ou encapsulées dans des pointeurs intelligents.
