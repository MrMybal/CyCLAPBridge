# CyCLAPBridge — Notes de version

[README](README.fr.md) · [English](VERSION.md)

**Bibliothèque, Studio et CLI : 0.2.3 · EN DÉVELOPPEMENT**

## Changements en 0.2.3

- Setup Windows x64 et mises à jour gérées par CyInstaller 0.1.1. En mode silencieux, le setup restaure les installations incomplètes et répare la version déjà installée. Studio confirme le démarrage après une mise à jour et propose une récupération après plusieurs démarrages non confirmés.
- CyMCPSDK 0.7.5 publie l’identité de Studio pour CyMCPHub, y compris lorsque le profil MCP est Protégé.
- Le manuel hors ligne utilise CyDoc 0.2.0. Il propose un tutoriel de conversion, un dépannage par symptôme et un graphe du cycle d’hébergement.

## Changements dans la 0.2.2

- CyMCPSDK 0.7.1 ajoute quatre profils pour le serveur MCP local. Free accepte l’adresse seule et lance automatiquement les demandes externes.
- Les préférences sans profil passent à Free. Studio conserve les choix explicites et démarre avec le serveur arrêté.
- La CLI JSON accepte l’adresse seule en Free et Local contrôlé. Jeton seul et Protégé demandent un jeton Bearer.

## Changements dans la 0.2.1

- Tchat natif dans Studio avec détection des fournisseurs, réponses progressives, arrêt, pièces jointes et restauration locale facultative.
- CyMCPSDK 0.7.0 alimente les outils communs à Studio, au MCP et à la CLI pour les formats, l’inspection, la conversion et le suivi des demandes.
- Le ZIP Windows inclut Studio, la CLI et le manuel bilingue hors ligne. Les commandes de conversion historiques restent disponibles en plus des outils JSON.

## Implémentation actuelle

- Paquet applicatif Studio séparé, avec exécutable à la racine et composants de conversion internes. Convertir livre les plugins compilés, payloads et notices ; le SDK développeur reste séparé.
- Bibliothèque statique C++20 autonome, Studio CyUI pour Windows/Linux/macOS et CLI de conversion.
- Hébergement et wrappers CLAP/VST3/LV2/JSFX, traitement float32, événements représentables, latence et état.
- Éditeurs Windows embarqués CLAP, VST3 HWND, LV2 WindowsUI et JSFX `@gfx`, y compris dans les façades CLAP.
- Hébergement AUv2, sources d’éditeur Cocoa et projets d’export AUv2/AUv3 ; validation Apple reportée.
- Manuel anglais/français hors ligne, Studio traduit, navigateur de fichiers commun, thèmes et aide F1.
- Presets natifs CMake/CPack : ZIP Windows, tar.gz Linux X11 et bundle macOS. Seul Windows est validé.

## Limites connues

- Cible native : Windows x64. Les compilations macOS et Linux ne sont pas validées ; les tests macOS sont reportés par le propriétaire.
- AAX est exclu. JSFX est réservé à l’entrée. AUv3 n’importe pas de fichiers arbitraires ; les exports demandent macOS, Xcode et la signature.
- L’API commune ne promet pas float64, SysEx, MIDI 2, modulation par voix ou traduction complète du transport.
- Les UI LV2 Atom/patch, l’adaptation Gtk/Qt, le dépôt de fichiers JSFX et les éditeurs VST3/LV2/JSFX hors Windows restent hors de l’intégration actuelle.
- Les DAW fournissent la supervision des processus, l’IPC et l’isolation de sécurité. Le code étranger conserve son comportement temps réel.
- Studio propose l’anglais par défaut et le français. Le ZIP applicatif Windows x64 est disponible dans la [préversion 0.2.2](https://github.com/MrMybal/CyCLAPBridge/releases/tag/v0.2.2) ; son périmètre de compatibilité suit les limites ci-dessus.

Ces notes ne maintiennent pas de liste détaillée de bugs confirmés. Consulter le [suivi des problèmes](https://github.com/MrMybal/CyCLAPBridge/issues) ; l’accès au dépôt peut être nécessaire. Cela ne signifie pas qu’il n’existe aucun bug.
