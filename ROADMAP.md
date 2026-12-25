# 🗺️ ROADMAP Stratégique & Spécifications Métier — BentoPack

> **Version de référence :** BentoPack Studio 1.0.0  
> **Statut global :** Socle logiciel complet (M0 à M11, M15, M17, M18, M19, M20 validés avec 100% de tests unitaires réussis). Addons moteurs Godot 4, Unity 6 et Unreal Engine 5 packagés et prêts à la distribution.  
> **Ligne directrice :** Focalisation sur la valeur ajoutée concrète pour les studios indépendants et pixel-artists, préservation de performances extrêmes, et refus catégorique des usines à gaz hors-scope.

---

## 🏛️ Historique des Jalons Clôturés & Validés (M0 — M20)

| Jalon | Intitulé | Portée & Livrables Validés |
|---|---|---|
| **M0** | **Assainissement Architectural** | Modèle unique `SpriteDocument`, découplage en 3 contrôleurs, RAII strict, scanlines contiguës, i18n trilingue (FR/EN/JA). |
| **M1** | **Édition Interactive Bounding Boxes** | 8 poignées interactives, déplacement groupé, outil découpe rapide (`Shift`), trim alpha automatique, effacement destructif. |
| **M2** | **Timeline & Gestionnaire d'Animations** | Ruban filmstrip fluide, modes Loop/Once/Ping-Pong, scrubber interactif, persistance `QSettings` des docks. |
| **M3** | **Points d'Ancrage & Pivots** | Réticule direct sur atlas/aperçu, 9 presets cardinaux, enveloppe d'animation anti-jittering, export des offsets. |
| **M4** | **Éditeur de Pixels Chirurgical** | Tracé Bresenham 1px, pipette, seau de remplissage, sélections rectangle/baguette magique, 7 palettes rétro authentiques. |
| **M5** | **Format Projet Natif `.bento`** | Archive ZIP compressée (Miniz), verrouillage `.session_lock`, crash recovery, time-travel Git intégré (LibGit2). |
| **M6** | **Empaquetage Avancé MaxRects** | Heuristiques BSSF, BAF, BLSF, BottomLeft, ContactPoint, contrainte POT ($2^n$), extrusion bordure anti-bleeding, déduplication de frames. |
| **M7** | **Filtres Graphiques & Traitement** | 9 plugins modulaires (Chroma BG, Despill, Outline, ColorSwap, ColorAdjust, RetroPalette, Rescale, MaxRects, TightPacking). |
| **M8** | **Empaquetage Polygonal & Maillages Serrés** | Marching Squares étanche, RDP, triangulation Ear-Clipping, réduction de 60-80% d'overdraw GPU, export Unity Tight, Godot ArrayMesh & Paper2D. |
| **M9** | **Compression de Textures VRAM (KTX2)** | Khronos `basis_universal` v2.50, modes UASTC 4x4 et ETC1S, Zstd niveaux 1-22, téléversement direct GPU sans décompression CPU. |
| **M10** | **Addons Moteurs (Godot, Unity, Unreal)** | **Godot 4 :** `godot-bentopack-addon` (AssetLib zip).<br>**Unity 6 :** `com.bentopack.importer` (UPM tgz, Tight Mesh, AnimationClips).<br>**Unreal 5 :** `BentoPack UE5 Plugin` (Fab zip, Render/Collision Geometry). |
| **M11** | **Architecture de Plugins Qt6 & SDK** | Externalisation des filtres et extracteurs en bibliothèques dynamiques (`QPluginLoader`), CMake config exportable. |
| **M15** | **Refonte Drag & Drop Filmstrip** | `FilmstripListWidget` dédié, drop linéaire 1D, indicateur bleu contrasté, découplage transactionnel sans récursion. |
| **M17** | **Calques Aseprite & Variantes Skin** | Structures `SpriteLayer` et `SpriteCel`, décodage/encodage binaire Aseprite complet (`CHUNK_LAYER`, `CHUNK_CEL` raw/zlib), profils de skins modulaires. |
| **M18** | **Édition de Pixels Multi-Calques** | Dock `LayerStackWidget` complet dans `PixelEditorDialog` (Z-order, opacité, modes de composition, merge, flatten), dessin multi-couches, onion skinning. |
| **M19** | **Maillage Intelligent CDT & Relief** | Triangulation Delaunay avec contraintes (CDT Bowyer-Watson), détection de crêtes chromatiques internes (RGB / Sobel), outils interactifs de sommets & couteau laser, application à toutes les frames d'animation. |
| **M20** | **Taxonomie Filtres & Pixel Editor** | Typage déclaratif `FilterModifierFlags` (`PixelModifier`, `GeometryModifier`, `AtlasModifier`), intégration directe des filtres dans le Pixel Editor avec live preview et Undo/Redo. |
| **M21** | **Éclairage 2D & Multi-Atlas Synchronisé** | Architecture Maître-Esclave pour textures Albedo, Normal (`_n`), Emissive (`_e`) et Specular (`_s`), préservation stricte des UVs, ponts Godot CanvasTexture et Unity URP. |
| **M16** | **Multi-Page Atlas & Spanning (VRAM)** | `MultiPagePacker` : partitionnement automatique multi-pages lors du débordement VRAM, heuristique de cohésion sémantique par animation (anti-texture-swapping), synchronisation multi-atlas par page. |
| **M-CLI** | **CLI & Mode Watch Daemon** | `bentopack-cli` avec mode daemon de surveillance en arrière-plan (`--watch`, détection récursive, debouncing, isolation `.lock`), drop-in TexturePacker. |
| **M-DEVOPS**| **CI/CD Multi-Plateforme** | Pipelines automatisés Windows (NSIS & ZIP), Linux (AppImage, DEB, RPM), macOS (ARM64/Intel DMG & .app), Haiku OS (`.hpkg`). |

---

## 🎯 Ordre de Priorité des Chantiers Futurs

```
┌────────────────────────────────────────────────────────────────────────┐
│                      FEUILLE DE ROUTE STRATÉGIQUE                      │
├─────┬───────────────────┬───────────────────────────────────┬──────────┤
│ Rang│ Jalon             │ Thématique                        │ Priorité │
├─────┼───────────────────┼───────────────────────────────────┼──────────┤
│ 1   │ STORES            │ Publication & Distribution Stores │ P0 - Imm.│
│ 2   │ M21 (LIGHTING)    │ Multi-Atlas Normal/Emissive Maps  │ P1 - Trés│
│ 3   │ M16 (MULTI-PAGE)  │ Multi-Page Atlas (Spanning VRAM)  │ P1 - Fort│
│ 4   │ M22 (VRAM-DEDUP)  │ Déduplication Cels & Delta-Patches│ [x] LIVRÉ │
│ 5   │ GUI-WATCH         │ Mode Hot-Reload Zéro-Clic (GUI)   │ [x] LIVRÉ │
│ 6   │ FILTERS-POLISH    │ Fignolage Extrusions & Filtres    │ P2 - Moy.│
│ 7   │ M12 (SUR-ANIM)    │ Sur-Animation (Weights & Sockets) │ P3 - Moy.│
│ 8   │ M14 (SIMD)        │ Vectorisation AVX2/NEON & Undo RAM│ P3 - Tech│
│ 9   │ FORMATS & SHOWCASE│ Export Apple .plist & Démo Web    │ P4 - Bas │
└─────┴───────────────────┴───────────────────────────────────┴──────────┘
```

---

## 🏪 Priorité 1 (P0) : Publication & Distribution sur les Stores Officiels

### 📌 Contexte & Objectif
Le code source, les binaires multi-plateformes et les trois packages d'addons moteurs sont terminés et validés par les tests d'intégration. La priorité absolue est de rendre BentoPack accessible là où travaillent les développeurs de jeux.

### 💰 Valeur Ajoutée Produit
* Passage du statut de « projet GitHub » à celui de **solution de référence packagée et reconnue**.
* Adoption organique immédiate par les créateurs Godot, Unity et Unreal via leurs gestionnaires de paquets natifs.

### 🛠️ Spécifications d'Exécution
1. **Godot Asset Library (`godot-bentopack-addon`) :**
   - Dépôt de l'archive ZIP sur l'AssetLib officielle (catégorie *2D Tools*, tags : `spritesheet`, `mesh`, `anti-overdraw`).
   - Guide d'intégration 1-clic pour Godot 4.3+.
2. **Unity Package Manager (UPM) & Unity Asset Store :**
   - Publication du package `com.bentopack.importer` sur le registre communautaire OpenUPM.
   - Soumission de la fiche Asset Store (catégorie *2D Tools / Textures & Sprites*).
3. **Epic Games Fab (`fab.com`) :**
   - Soumission du plugin Unreal Engine 5 `unreal-bentopack-plugin` compatible UE 5.3 à 5.5+.
4. **Distribution Desktop Autonome (Steam & Itch.io) :**
   - Fiches produit prêtes à l'emploi basées sur [`docs/STORE_DESCRIPTIONS.md`](file:///docs/STORE_DESCRIPTIONS.md).
   - Packaging NSIS/ZIP (Windows), AppImage autonome (Linux/SteamDeck), DMG universel (macOS).

### ⚠️ Risques & Écueils
* Rejet lors des revues éditeurs pour métadonnées incomplètes ou absence de captures d'écran calibrées.
* Divergence de versionnement entre l'application de bureau et les addons moteurs.

### 🧭 Conseil Senior : Must-Haves vs Barrières à Ne Pas Franchir
> [!IMPORTANT]
> **Must-Have :** Valider l'installation depuis une machine vierge en suivant rigoureusement la checklist de [`docs/STORE_DESCRIPTIONS.md`](file:///docs/STORE_DESCRIPTIONS.md).  
> 🚫 **Barrière à ne pas franchir :** Ne pas tenter de créer un compte éditeur payant personnalisé sur des plateformes exotiques avant d'avoir validé l'afflux d'utilisateurs sur Godot AssetLib, OpenUPM et GitHub Releases.

---

## 💡 Priorité 2 (P1) : M21 — Éclairage 2D & Multi-Atlas Synchronisé (Normal, Emissive, Specular) — [x] TERMINÉ / LIVRÉ

> [!NOTE]
> **Implémentation Livrée (100% CTest Passed) :**
> - Détection et isolation automatique des calques Aseprite suffixés `_n`, `_normal`, `_e`, `_emissive`, `_s`, `_specular`.
> - Zéro pollution de la diffuse albedo lors du rendu des frames.
> - Algorithme Maître-Esclave (`MultiAtlasPacker`) appliquant strictement les mêmes coordonnées UV, dimensions, paddings et extrusions aux atlas esclaves.
> - Couleurs neutres conformes aux standards GPU (Bleu tangent `128,128,255,0` pour les normales, transparent pour l'émissif et spéculaire).
> - Option Y-Flip (inversion du canal vert) pour compatibilité totale OpenGL (Godot) vs DirectX (Unity/Unreal).
> - Liaison native Godot 4 `CanvasTexture`, Unity 6 URP 2D et Unreal Paper2D.
> - Intégration complète dans `ExportDialog` et validation par tests unitaires dédiés.

### 📌 Contexte & Problématique Métier
La 2D contemporaine (Unity URP 2D, Godot 4 `CanvasTexture`, Unreal Paper2D) s'appuie massivement sur l'éclairage dynamique (point lights, torches, ombres en temps réel).
* Les artistes créent plusieurs calques par sprite : Albedo (diffuse), Normal Map (tangent-space), Emissive (glow) et Specular (rugosité).
* **Le point de friction majeur :** Si les planches de normales ou d'émissif sont packagées séparément, le rognage (*trim*), la rotation ou l'optimisation MaxRects modifient le positionnement d'une texture à l'autre. Les coordonnées UV entre la couleur et la normal map se désalignent complètement, détruisant l'éclairage dans le moteur.

### 💰 Valeur Ajoutée Produit
* Économise des heures de travail méticuleux et fastidieux à un Technical Artist.
* Argument de vente déterminant auprès des studios professionnels réalisant des metroidvanias ou RPGs modernes.

### 🛠️ Spécifications Techniques
1. **Convention de Naming Automatique :**
   - Détection des calques Aseprite ou fichiers suffixés selon les conventions de l'industrie :
     - `_n` ou `_normal` : Texture de normales tangent-space.
     - `_e` ou `_emissive` : Texture émissive (Auto-illumination / Glow).
     - `_s` ou `_specular` : Texture de spécularité / rugosité.
2. **Empaquetage Maître-Esclave (*Master-Slave Atlas Packing*) :**
   - **Atlas Maître (Albedo) :** Calcule l'arrangement optimal (MaxRects ou maillage polygonal M8/M19, rotation 90°, trimming alpha et marges d'extrusion).
   - **Atlas Esclaves (Normal, Emissive, Specular) :** Instanciés aux mêmes dimensions. BentoPack réplique **strictement les mêmes rectangles, découpes, rotations et triangles UV**.
   - **Remplissage neutre des paddings :**
     - Normal Maps : Bleu neutre tangent-space `RGBA(128, 128, 255, 255)` (vecteur $(0, 0, 1)$).
     - Emissive & Specular : Noir transparent `RGBA(0, 0, 0, 0)`.
3. **Liaison Moteur Automatique :**
   - **Godot 4 (`.tres`) :** Génération d'une ressource native `CanvasTexture` associant automatiquement `diffuse_texture`, `normal_texture` et `specular_texture`.
   - **Unity 6 (`.unity.json`) :** Enregistrement des textures secondaires dans les métadonnées pour liaison directe au shader URP Sprite-Lit.
   - **Unreal 5 (`.paper2d.json`) :** Injection des slots de textures dans l'instance de matériau Paper2D.

### ⚠️ Risques & Écueils
* Bords de sprites étirés produisant des artefacts de normale sur les zones de padding extrudé.
* Normal maps inversées selon l'orientation de l'axe Y (Godot vs Unity/Unreal).

### 🧭 Conseil Senior : Must-Haves vs Barrières à Ne Pas Franchir
> [!TIP]
> **Must-Have :** Fournir une option de bascule claire pour inverser le canal vert (Y-Flip) de la Normal Map selon le moteur cible.  
> 🚫 **Barrière à ne pas franchir (Anti-Usine à Gaz) :** **Ne PAS coder de générateur procédural de normal maps** (estimations de reliefs par filtres Sobel ou conversion hauteur-vers-normales dans BentoPack). Des logiciels tiers spécialisés (Laigter, Sprite Illuminator) font déjà cela très bien. BentoPack doit rester le roi incontesté du packaging, de la synchronisation géométrique et de l'export moteur sans perte.

---

## 🗂️ Priorité 3 (P1) : M16 — Multi-Page Atlas & Spanning (Gestion du Débordement VRAM) — [x] TERMINÉ / LIVRÉ

> [!NOTE]
> **Implémentation Livrée (100% CTest Passed) :**
> - `MultiPagePacker` ([`multipagepacker.h`](file:///BentoPack/include/packer/multipagepacker.h), [`multipagepacker.cpp`](file:///BentoPack/src/packer/multipagepacker.cpp)) intégrant l'heuristique de cohésion sémantique par animation (anti-texture swapping).
> - Découpage séquentiel ordonné pour les animations dépassant la capacité d'une page vierge.
> - Intégration complète de la synchronisation Multi-Atlas M21 (Normal, Emissive, Specular) par page.
> - Correction de l'expansion rectangulaire asymétrique dans `AtlasPacker::packMaxRects`.
> - Validation par la suite automatisée `test_multipage_packer` (8/8 tests passés avec succès).

### 📌 Contexte & Problématique Métier
En production réelle (RPG avec des centaines de monstres, personnages avec des dizaines d'animations), un projet dépasse rapidement les limites de taille d'une seule texture (ex. contrainte stricte de $2048 \times 2048$ sur mobile bas de gamme ou $4096 \times 4096$ sur Switch).
* À ce jour, le packing échoue ou tronque les sprites si la surface totale excède la texture maximale.

### 💰 Valeur Ajoutée Produit
* Permet d'importer et d'empaqueter de gigantesques banques d'animations sans devoir découper manuellement son projet en plusieurs fichiers `.bento`.

### 🛠️ Spécifications Techniques
1. **Algorithme de Partitionnement Multi-Pages :**
   - Découpage ordonné en pages successives (`page_0.png`, `page_1.png`, etc.) respectant la taille maximale par page et la contrainte Power of Two ($2^n$).
   - **Heuristique de cohésion sémantique :** Regrouper en priorité les frames d'une même animation sur la même page d'atlas afin d'éviter les changements de texture GPU (*texture swaps / state switches*) en plein milieu d'une séquence.
2. **Mise à Jour des Descripteurs Moteurs :**
   - **Godot 4 :** Plusieurs `CompressedTexture2D` déclarées dans le `.tres`, chaque `AtlasTexture` pointant vers l'ID de sa page.
   - **Unity :** Indexation de la texture source par sprite dans `.unity.json`.
   - **Unreal Engine 5 :** Référencement de la texture parente pour chaque `RenderGeometry`.
   - **LibGDX / Spine (`.atlas`) :** Déclaration native des blocs de pages successifs.

### ⚠️ Risques & Écueils
* Explosion du nombre de pages si l'algorithme glouton découpe mal les grands sprites.
* Risque de texture thrashing si les frames d'une même animation sont éparpillées sur plusieurs pages.

### 🧭 Conseil Senior : Must-Haves vs Barrières à Ne Pas Franchir
> [!IMPORTANT]
> **Must-Have :** Règle stricte dans le partitionneur : « Une animation complète ne doit jamais être coupée sur deux pages sauf si elle dépasse physiquement la surface d'une page entière ».  
> 🚫 **Barrière à ne pas franchir :** Ne pas concevoir un gestionnaire d'atlas virtuel avec streaming dynamique de sous-tuiles. La gestion du chargement mémoire en jeu appartient au moteur de jeu (Godot/Unity/UE), pas à l'outil d'atlas.

---

## ✂️ Priorité 4 (P2) : [x] TERMINÉ / LIVRÉ — M22 : Déduplication Modulaire par Cels & Deltas (Trim & Link VRAM)

### 📌 Contexte & Problématique Métier
Dans les animations de personnages (idle, respiration, clignement des yeux) ou d'objets (torche allumée), plus de 80% des pixels de l'image restent immobiles entre les frames. Les stocker intégralement à chaque frame dévore de la surface d'atlas et de la mémoire GPU inutilement.

### 💰 Valeur Ajoutée Produit
* Réduction de 30% à 50% de la surface d'atlas requise sur les longues boucles d'animation.
* Double argument commercial : réduction drastique de l'overdraw GPU et compression mémoire VRAM.

### 🛠️ Spécifications Techniques
1. **Déduplication des Cels Liés Aseprite (*Linked Cels*) :**
   - Exploitation de la structure de calques M17/M18.
   - Hachage 64 bits ultra-rapide (`XXH3`) de chaque cel au chargement.
   - Si un cel est répété (ex. corps immobile pendant que seuls les yeux changent sur un calque supérieur), le cel est écrit **une seule fois** dans l'atlas. Les UVs des différentes frames pointent vers cette région partagée.
2. **Extraction Différentielle de Sous-Rectangles (*Delta-Patch Slicing*) :**
   - Détection des pixels modifiés entre une frame et sa référence.
   - Si la surface modifiée est faible ($\le 25\%$ de l'enveloppe du sprite) :
     - Isolation de la *dirty bounding box* sous forme de patch léger.
     - Sauvegarde d'un décalage de pivot relatif $(dx, dy)$ pour reconstitution exacte dans le moteur.
3. **Déduplication de Frames Complètes :**
   - Mutualisation complète du rectangle d'atlas et du maillage polygonal pour les frames strictement identiques.

### ⚠️ Risques & Écueils
* Complexité accrue du runtime si les moteurs doivent gérer des compositions multi-sprites par frame.

### 🧭 Conseil Senior : Must-Haves vs Barrières à Ne Pas Franchir
> [!WARNING]
> **Arbitrage Senior Critique — Le Piège de la Découpe en Micro-Tuiles :**  
> ❌ **À REJETER ABSOLUMENT :** Découper arbitrairement chaque frame en une mosaïque de micro-blocs (ex. tuiles 8x8 px). En théorie, la VRAM diminue légèrement. En pratique, le nombre de polygones, de quads et de **draw calls GPU explose**, anéantissant les performances d'affichage du jeu vidéo.  
>  **La Voie Royale :** Dédupliquer au niveau sémantique des **Cels Aseprite** et des **Delta-Patches rectangulaires**. Zéro surcharge de draw calls inutiles.

---

## ⏱️ Priorité 5 (P2) : GUI-WATCH — Mode Hot-Reload Zéro-Clic Intégré dans l'Interface — [x] TERMINÉ / LIVRÉ

> [!NOTE]
> **Implémentation Livrée (100% CTest Passed) :**
> - **Gestionnaire central `LiveWatchManager`** : surveillance fine via `QFileSystemWatcher`, temporisation anti-rebond (*debouncing* 250 ms par défaut), vérification de stabilité de fichier binaire (taille non nulle, descripteur en lecture seule débloqué, vérification d'en-tête binaire Aseprite `0xA5E0` ou PNG).
> - **Recompilation & Ré-export non bloquant** : traitement asynchrone hors thread principal via `QtConcurrent::run()`, évitant tout gel de l'interface graphique utilisateur.
> - **Boîte de configuration ergonomique `WatchConfigDialog`** :
>   - **Quoi surveiller** : Fichier unique ou dossier complet, filtres d'extensions (`*.ase;*.aseprite;*.png`), détection automatique via bouton « 📌 Projet actuel ».
>   - **Où exporter** : Répertoire de destination, nom de base, prévisualisation interactive en direct du chemin généré (`hero.tres`, `hero.prefab`, etc.).
>   - **Options Moteur complètes** : Choix du format moteur (Godot 4, Unity, Unreal Paper2D, TexturePacker JSON), compression VRAM KTX2 / Basis Universal (UASTC / ETC1S), découpage maillage Tight Polygon CDT Delaunay, déduplication modulaire des cels (M22 XXH3 64-bit), patchs delta d'animation, Power of Two et rognage.
> - **Intégration transparente `MainWindow`** :
>   - Action à bascule dans la barre d'outils et menu Fichier avec raccourci dédié `Ctrl+Alt+W`.
>   - Widget bouton interactif dans la barre d'état avec badges dynamiques (Inactif, En écoute, Recompilation, À jour avec horodatage, Erreur) et ouverture directe de la boîte de configuration au clic.
>   - Internationalisation i18n complète à 100% sur les 16 langues supportées sans chaîne inachevée.
>   - Suite de tests unitaires dédiée `test_live_watch` validée avec succès.

---

## 🎨 Priorité 6 (P2) : FILTERS-POLISH — Fignolage des Extrusions & Filtres (Intégration M21 Éclairage 2D) — [x] TERMINÉ / LIVRÉ

> [!NOTE]
> **Implémentation Livrée (100% CTest & Tests Unitaires Validés) :**
> - **Extrusion Paramétrique & Serrage d'Angles 8-connectés (*8-Connected Corners Clamping*) :**
>   - Support d'une profondeur d'extrusion de 1 à 4 px dans `AtlasPacker` et `AtlasPackingDialog`.
>   - Répétition intelligente des pixels de bordure et des diagonales extérieures (`findNearestOpaque()`) pour éliminer tout pixel noir ou transparent lors de l'échantillonnage bilinéaire ou de mipmapping oblique dans les moteurs de jeux.
> - **Filtre Despill Perceptuel CIELAB & Suppression de Chroma Spill :**
>   - Conversion colorimétrique sRGB $\to$ Linear $\to$ CIE XYZ (illuminant D65) $\to$ CIE $L^*a^*b^*$ avec calcul de distance euclidienne $\Delta E_{ab}$.
>   - Mode **Chroma Spill Suppression** (formule VFX matte despill) : neutralise la réflexion verdâtre/bleutée du fond vert/bleu sans décolorer les teintes du personnage et en préservant strictement le canal alpha.
> - **Générateur de Normal Maps Tangentes M21 (`NormalGeneratorFilter`) :**
>   - Dérivation de carte de hauteur et convolution par gradients de Sobel/Scharr 3x3 avec force de relief réglable.
>   - **Biseautage volumétrique de silhouette alpha (*Pillow 3D Contour*)** : calcule la courbure 3D sur les bords extérieurs du sprite pour conférer du volume aux sprites 2D plats.
>   - Prévisualisation interactive 2D avec source de lumière ponctuelle orientable (angle et élévation).
>   - Inversion configurable de l'axe Y (standard OpenGL / Godot vs DirectX / Unreal).
>   - Destination au choix : carte auxiliaire M21 (`_n`) synchronisée avec l'atlas maître ou remplacement de la planche active.
> - **Générateur de Cartes d'Émission M21 (`EmissiveGeneratorFilter`) :**
>   - Deux modes de détection : **Seuil de Luminance** avec atténuation progressive (*Soft Knee*) et **Isolation Chromatique / Clé de Couleur** (pour isoler spécifiquement néons, runes magiques, yeux ou flammes).
>   - Multiplicateur de boost d'intensité (0.5x à 5.0x) pour shaders bloom URP / Godot WorldEnvironment.
>   - Fond noir opaque ou transparent selon les besoins de blending du moteur de jeu.
>   - Destination au choix : carte auxiliaire M21 (`_e`) ou planche active.
> - **Architecture Undo/Redo & Rollback Non-Destructif :**
>   - Commande réversible dédiée `SetAuxiliaryMapCommand` garantissant l'annulation/rétablissement instantané des cartes de matériaux M21.
>   - Sauvegarde et restauration automatique des états auxiliaires dans `FilterDialogBase` en cas d'annulation (*Cancel / Escape*).
>   - Nouvelle catégorie de menu `2D Lighting & Materials (M21)` dans `FilterMenuBuilder`.
> - **Qualité & Internationalisation :**
>   - Suite de tests unitaires `test_filters` enrichie et validée (19/19 tests passés avec succès).
>   - 100% des chaînes traduites et compilées (`.qm`) sur les 16 langues supportées sans la moindre chaîne inachevée.

---

## 🦴 Priorité 7 (P3) : M12 — Sur-Animation 2D & Métadonnées de Déformation

### 📌 Contexte & Arbitrage Senior
Les développeurs souhaitent apporter de la vie à leurs sprites 2D en les animant avec des **Vertex Shaders** (mouvement de vent dans les cheveux, flottaison d'une cape, respiration, secousse d'impact).
* BentoPack ne doit pas devenir un éditeur d'animation squelettique concurrent de Spine ou DragonBones (hors-scope complet).
* En revanche, BentoPack est l'outil idéal pour générer et injecter les **métadonnées géométriques** nécessaires aux shaders.

### 🛠️ Spécifications Techniques
1. **Poids de Sommets & Peinture d'Influence (*Vertex Colors / Wind Weights*) :**
   - Attribut de poids normalisé $[0.0, 1.0]$ par sommet dans `SpriteBox`.
   - Outil pinceau d'influence dans le Pixel Editor avec aperçu thermique (bleu = fixe, rouge = mobile).
   - Export immédiat dans les attributs de sommets : `ArrayMesh::ARRAY_COLOR` (Godot), `Sprite.OverrideGeometry.colors` (Unity), Vertex Data Paper2D (Unreal).
   - *Consommation immédiate :* Un shader de vent Godot fonctionne sans aucune configuration supplémentaire.
2. **Points d'Accroche (*Sockets / Attach Pins*) :**
   - Coordonnées nommées (ex. `socket_hand`, `socket_weapon`, `socket_hat`) synchronisées par frame d'animation pour épingler des armes ou des émetteurs de particules.
3. **Grilles Régulières Déformables :**
   - Génération d'une triangulation régulière $M \times N$ pour bannières, drapeaux et surfaces liquides.

### 🧭 Conseil Senior : Must-Haves vs Barrières à Ne Pas Franchir
> [!WARNING]
> 🚫 **Barrière à ne pas franchir :** **Ne JAMAIS implémenter de système de squelette 2D interne avec rigging IK et déformation matricielle complexe.** Ce serait une dérive colossale de scope. Restons concentrés sur les métadonnées géométriques consommables par les shaders des moteurs.

---

## ⚡ Priorité 8 (P3) : M14 — Optimisations SIMD (AVX2 / NEON) & Mémoire Grands Atlas

### 📌 Contexte & Spécifications
Pour garantir la fluidité sur des atlas de très haute résolution (8K, 16K) :
1. **Snapshotting Différentiel Undo (*Dirty Rects*) & Scanlines Directes (Palier 1 - Complété) :**
   - Calcul de bounding box différentielle accélérée par `std::memcmp` via [`PixelHash::computeDirtyRect`](file:///home/oktail/Documents/GitHub/BentoPack/BentoPack/include/image/pixelhash.h).
   - Intégration de [`patchAtlasDirect`](file:///home/oktail/Documents/GitHub/BentoPack/BentoPack/include/model/spritedocument.h) et mise à jour de [`ApplyFilterCommand`](file:///home/oktail/Documents/GitHub/BentoPack/BentoPack/include/commands/filtercommands.h) et [`EditSpritePixelsCommand`](file:///home/oktail/Documents/GitHub/BentoPack/BentoPack/src/commands/commands.cpp) pour ne stocker que les sous-rectangles modifiés au lieu de cloner l'image entière de l'atlas (division par 100 à 1000 de la RAM Undo sur 4K/8K/16K).
   - Remplacement des appels lents `QImage::pixel(x,y)` / `setPixel(x,y)` par des accès directs par pointeurs `constScanLine` / `scanLine` et arithmétique binaire dans les filtres (`ColorSwap`, `Despill`, `Outline`, `ColorAdjust`).
2. **Vectorisation SIMD Dédiée (AVX2 complété / NEON en fallback scalaire) (Palier 2) :**
   - Détection dynamique et sécurisée du CPU sans risque de `SIGILL` via [`CpuFeatures::hasAvx2()`](file:///home/oktail/Documents/GitHub/BentoPack/BentoPack/include/simd/cpu_features.h) et [`CpuFeatures::hasNeon()`](file:///home/oktail/Documents/GitHub/BentoPack/BentoPack/include/simd/cpu_features.h).
   - Noyaux vectorisés AVX2 [`SimdKernels::colorSwapRow`](file:///home/oktail/Documents/GitHub/BentoPack/BentoPack/include/simd/simd_kernels.h) et [`SimdKernels::despillChromaRow`](file:///home/oktail/Documents/GitHub/BentoPack/BentoPack/include/simd/simd_kernels.h) avec attribut `__attribute__((target("avx2")))` scopé aux fonctions (zéro fuite AVX2 hors kernels), contrat `src != dst` garanti et fallback scalaire bit-exact.
   - `simd_kernels_neon.cpp` délègue actuellement au fallback scalaire (implémentation des intrinsèques ARM64 NEON à finaliser et valider sur matériel/CI ARM64).

---

## 🛡️ Synthèse des Garde-Fous & Règles de Décision Senior

| Domaine |  À Réaliser en Priorité (Must-Have) | 🚫 À Rejeter Absolument (Usine à Gaz) |
|---|---|---|
| **Éclairage 2D** | Multi-atlas synchronisé maître-esclave, liaison `CanvasTexture` / URP. | Générateur procédural interne de normal maps. |
| **Optimisation VRAM** | Déduplication sémantique des *Linked Cels* et des *Delta-Patches*. | Découpage aveugle en micro-tuiles (explose les draw calls GPU). |
| **Sur-Animation** | Poids de sommets pour vertex shaders et sockets d'attache d'accessoires. | Moteur d'animation squelettique 2D concurrent de Spine. |
| **Grands Atlas** | Partitionnement multi-pages avec respect de la cohésion des animations. | Moteur de streaming virtuel de sous-tuiles. |
| **Hot-Reload** | Watcher en tâche de fond avec debouncing et ré-export sans clic. | Modification directe de la mémoire vive interne du moteur de jeu. |

---

## 🕹️ Liste de Noël des Vieux Puristes & Rétro-Archivistes (M-RETRO / Horizons Futurs)

> **Vision à long terme :** Faire de BentoPack le pont définitif entre 40 ans d'histoire du pixel art et les pipelines modernes, en envoyant définitivement à la retraite les utilitaires préhistoriques Windows 98 / XP (*YY-CHR*, *Tile Molester*, scripts Python bricolés).

### 1. 📥 Module d'Import Tuiles Brutes & Dumps ROM (*Consoles Rétro 8/16/32-bits*) [Implémenté - `extractor_retro_tile`]
* **✅ Décodeur Universel de Bitplanes, Tuiles & Dumps VRAM/ROM (`.chr`, `.bin`, `.nes`, `.gb`, `.gbc`, `.sfc`, `.smc`, `.md`, `.gen`, `.tim`, `.vram`) :**
  * **Magie Zero-Config (`RomProbe`) :**
    * Détection automatique des en-têtes et formats :
      * En-tête iNES (`NES\x1a`) avec calcul automatique de l'offset du CHR-ROM sans configuration manuelle (`16 + prgBanks * 16384`).
      * Logo Nintendo Game Boy (offset `0x0104`).
      * Signature Sega Mega Drive (`"SEGA"` à l'offset `0x0100`).
      * En-tête SNES Copier / SMC (512 octets skippés automatiquement).
      * PlayStation 1 TIM (`0x10`) : parsing direct des dimensions VRAM, du CLUT (palette 16 ou 256 couleurs BGR555) et des modes 4bpp, 8bpp et direct 16bpp.
    * Scanneur heuristique d'entropie et de cohérence spatiale (`RomProbe::findGraphicOffset`) : scanne les ROMs sans en-tête pour contourner le code machine (PRG) et se caler directement sur les banques graphiques cohérentes.
  * **Formats de décodage matériel supportés :**
    * **NES / Famicom (2bpp Planar) :** 16 octets/tuile (8 octets plan 0 + 8 octets plan 1).
    * **Game Boy / GBC (2bpp Interleaved) :** 16 octets/tuile (plans entrelacés ligne par ligne).
    * **Super Nintendo / SNES (4bpp Planar) :** 32 octets/tuile (plans 0/1 entrelacés puis 2/3).
    * **Super Nintendo / SNES (3bpp Planar) :** 24 octets/tuile (plans 0/1 entrelacés 16 octets + plan 2 8 octets, Mode 0 / polices).
    * **Sega Mega Drive / Genesis (4bpp Chunky / Nibbles linéaires) :** 32 octets/tuile (2 pixels par octet, valeurs 0–15).
    * **Master System / Game Gear (4bpp Planar Chunky) :** 4 octets par ligne de 8 pixels.
    * **SNK Neo-Geo (4bpp Sprite Tile 16x16) :** 128 octets par tuile 16x16 décomposée en 4 quadrants 8x8.
    * **Sony PlayStation 1 TIM (4bpp, 8bpp indexé avec CLUT, 16bpp direct BGR555).**
    * **Raw Linear 8bpp Chunky :** Pour dumps VRAM linéaires d'émulateurs (1 octet/pixel).
  * **🎯 Motifs d'Assemblage & Meta-Tuiles (*Tile Patterns* inspiré de SNESTilesKitten) :**
    * Reconstitution automatique évitant la fragmentation en tranches horizontales des sprites multi-tuiles :
      * `8x8 Linear` : Défilement linéaire standard pour décors et arrière-plans.
      * `16x16 Sprites (2x2 Sequential)` : 4 tuiles consécutives réassemblées en bloc $16\times 16$ (très fréquent sur les jeux Capcom SNES/Genesis comme *Aladdin*, *Mega Man X*).
      * `16x16 Sprites (SNES VRAM Stride 16 / 32)` : Décodage avec décalage de ligne VRAM (+16 ou +32 tuiles pour la moitié inférieure).
      * `32x32 Sprites (4x4 Matrix)` : 16 tuiles consécutives réordonnées en matrice $32\times 32$.
      * `32x32 Sprites (2x2*4 Quad SNESTilesKitten p32x32A)` : 4 quadrants $16\times 16$ réassemblés.
    * Grille interactive avec surbrillance bleue/or des délimitations de sprites $16\times 16$ et $32\times 32$.
    * Largeur de grille par défaut calée sur la largeur native VRAM console (16 tuiles = 128 px sur SNES).
  * **🎨 Palette Studio & Scanneur ROM BGR555 / BGR333 :**
    * Recherche heuristique et détection automatique des blocs de palettes 16 couleurs (BGR555 SNES/GBA et BGR333 Genesis) au sein de la ROM.
    * Saisie manuelle de l'adresse hexadécimale du CLUT / palette (avec pas `-32B`, `-16B`, `+16B`, `+32B`) pour caler la palette exacte du jeu.
    * Bandeau visuel interactif de 16 pastilles numérotées (indices 0 à 15) avec damier sur la couleur 0 transparente.
    * Contrôle de zoom fluide (1x, 2x, 3x, 4x, 6x) en filtre au plus proche (*nearest-neighbor*) pour préserver la netteté du pixel art.
  * **Assemblage automatique & Slicing (`SpriteDetector`) :** Reconstitution de planches de tuiles avec transparence sur l'index 0 et vectorisation/découpage automatique des sprites prêts à l'emploi.
  * **Export Homebrew (`write()`) :** Ré-encodage et export direct en tuiles brutes NES 2bpp, Game Boy 2bpp, Genesis 4bpp ou SNES 4bpp pour les développeurs homebrew.

### 2. 💾 Formats Cultes Micro & DOS (Amiga, Atari, PC 90s)
* **✅ Format Apple / Cocos2d-x (`.plist` XML) [Implémenté - `extractor_plist`] :**
  * Support complet des formats Cocos2d-x / TexturePacker (Format 2 et Format 3).
  * Import/Export XML avec découpage de sprites (`textureRect`), offsets (`spriteOffset`), rotation anti-horaire 90°, et texture compagne PNG/VRAM.
* **✅ Amiga IFF / ILBM (`.iff`, `.lbm`, `.ilbm`) [Implémenté - `extractor_iff`] :**
  * Le standard sacré de **Deluxe Paint** (Amiga OCS/ECS/AGA & PC MS-DOS).
  * Décodage et encodage complet des bitplanes entrelacés (1 à 8 bpp, TrueColor 24 bpp, et chunks `PBM ` chunky).
  * Support matériel du mode **EHB** (*Extra Half-Brite*, 64 couleurs via division RVB/2 des 32 registres) et **HAM6 / HAM8** (*Hold-And-Modify*).
  * Compression et décompression RLE **ByteRun1** (PackBits Amiga standard), gestion du plan de masque (`mskHasMask`) et couleur transparente (`mskHasTransparentColor`).
* **✅ ZSoft PCX (`.pcx`) [Implémenté - `extractor_pcx`] :**
  * Le format roi du jeu DOS des années 90 (*Doom, Duke Nukem 3D, Commander Keen, Mortal Kombat PC*).
  * RLE 8-bit indexé avec décodage/encodage direct, marqueur VGA 256 couleurs (`0x0C` à EOF - 769 octets), 24-bit 3-planes, et segmentation automatique via `SpriteDetector`.

### 3. 📱 Formats Structurés Portables & Fantasy Consoles
* **Nintendo Nitro SDK (`.ncgr` + `.ncer` + `.nclr`) — GBA & Nintendo DS :**
  * Extraction et liaison directe : `.ncgr` (tuiles graphiques) + `.nclr` (palette) + `.ncer` (cellules/meta-sprites assemblés avec offsets relatifs).
  * Recréation immédiate des frames d'animation et de leurs points de pivot sans découpage manuel.
* **Fantasy Consoles (PICO-8 & TIC-80) :**
  * **✅ PICO-8 (`.p8`) [Implémenté - `extractor_pico8`] :**
    * Import/Export direct des cartouches PICO-8 avec parsing des sections texte `__gfx__` (grille native $128\times 128$ en 4bpp, 16 couleurs officielles avec couleur 0 transparente) et `__gff__` (flags matériels de sprites 8 bits).
    * Découpage automatique en tuiles $8\times 8$ (sprites 0 à 255) et quantification colorimétrique euclidienne pour l'export.
  * Import des cartouches TIC-80 (`.tic`).

### 4. 🌊 Palette Cycling & Color Shifting (Animation de Palettes d'Époque)
* Outil de visualisation et de prévisualisation du *Color Cycling* (effets d'eau qui coule, cascades, néons ou lave animés sans multiplier les frames, façon Mark Ferrari / Deluxe Paint).
* Export de la table de cyclage vers Godot / Unity sous forme de mini-LUT ou de texture 1D pour consommation par un shader d'indexation.

### 5. 📏 Linter de Contraintes Matérielles Rétro (*Hardware Constraints Linter*)
* Mode d'analyse non destructif pour développeurs homebrew et demakes :
  * **Limite de sprites par scanline :** Avertissement visuel si plus de 8 sprites 8px s'alignent horizontalement (dépassement PPU NES/SMS/GB provoquant historiquement du flickering).
  * **Budget de tuiles VRAM :** Jauge indiquant le pourcentage de VRAM consommé par rapport à la capacité d'une cartouche cible (ex. 128 ou 256 tuiles max).

### 6. ⚙️ Générateur de Code Source C / ASM (Export Direct sans Moteur)
* Pour les projets homebrew bare-metal ou ciblant les SDK rétro :
  * **Tableaux C bruts :** Export sous forme de fichier d'en-tête `.h` (`const uint8_t sprite_walk[] = { 0x00, 0x1F, ... };`) prêt pour **SGDK** (Mega Drive), **GBDK / GB Studio** (Game Boy) ou **cc65** (NES).
  * **Directives Assembleur :** Export sous forme de données `.asm` (`.byte` ou `dc.b`) pour architectures 6502, Z80 ou 68000.

---

### 🛡️ Garde-Fou Senior pour la Liste de Noël
> [!WARNING]
> **Règle d'or :** BentoPack **n'est pas** un émulateur, ni un assembleur de ROMs.
> Toutes ces fonctionnalités rétro doivent être implémentées sous forme de **plugins d'extraction I/O (`ExtractorPlugin`)** ou d'**exportateurs de texte**, sans jamais alourdir le noyau C++ `BentoPackCore`. BentoPack reste un outil de packaging et d'interfaçage graphique ultra-rapide.
