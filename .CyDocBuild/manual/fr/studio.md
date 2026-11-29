---
id: studio
title: Créer un wrapper
description: Choisir une source et livrer un plugin compilé dans un autre format.
section: Guide utilisateur
parent: overview
order: 10
sourceRevision: 9
previous: quickstart#load
next: distribution#files
---

```image
{"id":"studio-interface","src":"assets/studio-fr.png","alt":"Formulaire Studio avec sélection des formats source et cible","controls":"minimal"}
```

## Choisir l’entrée {#input}

```steps
{
  "items": [
    {
      "title": "Choisir les formats",
      "body": "Dans Studio, choisir le format source à gauche et le format cible à droite. Consulter la [matrice des formats](doc:formats#matrix) pour les limites par plateforme.",
      "result": "Le formulaire est prêt à recevoir une entrée au format choisi."
    },
    {
      "title": "Sélectionner le plugin ou le script",
      "body": "Utiliser **Fichier** pour un fichier de plugin ou une source JSFX, ou **Bundle** pour un dossier de plugin.",
      "result": "Studio affiche le chemin choisi sous **Plugin d’entrée**."
    },
    {
      "title": "Nommer le résultat",
      "body": "Choisir un nouveau dossier de destination et renseigner **Nom du résultat**.",
      "troubleshooting": "Si le dossier existe déjà, choisir [une nouvelle destination](doc:troubleshooting#conversion)."
    }
  ]
}
```

Pour essayer avec une source connue, suivre le [tutoriel JSFX vers CLAP](doc:quickstart).

## Inclure les ressources {#resources}

Le dossier facultatif de ressources/imports doit contenir l’entrée sélectionnée et ses fichiers associés. Leurs chemins relatifs sont conservés. Cela sert aux imports JSFX, aux images et aux ressources de plugins. Choisir une destination extérieure à ce dossier source. Les banques, les dépendances externes et les autorisations restent sous la responsabilité de l’éditeur du plugin.

## Générer et compiler {#build}

Choisir **Convertir**. Studio prépare ses composants, réalise la conversion en arrière-plan et livre le plugin compilé, son payload et ses notices dans le dossier de destination. Consulter le journal de conversion en cas d’échec. L’application est déjà compilée ; la conversion des plugins demande encore CMake 3.27+ et un compilateur C++20 natif. Sous Windows, installer Visual Studio 2022 avec Développement Desktop en C++ et un SDK Windows. Les emplacements CMake courants sont détectés automatiquement.

Pour une sortie LV2, la conversion lance un outil de métadonnées qui charge le plugin. Cet outil n’est pas une sandbox de sécurité.

Après réussite, **Ouvrir le résultat** ouvre le dossier des artefacts. Garder le wrapper, son `CyCLAPBridge-payload` et ses `CyCLAPBridge-licenses` ensemble. Rien n’est installé automatiquement dans les dossiers de plugins d’un DAW. Suivre la procédure normale de découverte du DAW pour installer le résultat complet.

Si la compilation échoue, relever l’erreur exacte dans le **Journal de conversion**, puis suivre [les vérifications de compilation](doc:troubleshooting#conversion). Après une compilation réussie, consulter [les vérifications de chargement](doc:troubleshooting#loading) si le DAW ne trouve pas le wrapper.

## Choisir un plugin dans un module {#selection}

Studio utilise par défaut le premier plugin compatible d’un module multiple. Saisir son ID CLAP, son URI LV2 ou son ID de classe VST3 dans **ID du plugin (facultatif)** sous **Options avancées** pour sélectionner un plugin précis. La [CLI](doc:cli#selection) propose l’option équivalente `--plugin-id` ainsi que des options supplémentaires de bundle Apple.

## Langue, thème et outils {#settings}

Choisir l’anglais ou le français et un thème en haut. Les préférences sont conservées dans le dossier de configuration de l’utilisateur du système. Le navigateur de fichiers commun utilise les racines locales ; les chemins complets peuvent aussi être collés dans les champs. Les options avancées sélectionnent l’ID du plugin et permettent d’adapter CMake, le générateur, l’architecture et la configuration au besoin.

## Mises à jour sous Windows {#updates}

Ouvrir **Mises à jour** dans une installation gérée. CyInstaller recherche les versions et propose d’appliquer ou de reporter une mise à jour vérifiée. Attendre la fin des conversions avant de lancer la mise à jour. Garder les projets et les plugins convertis dans ses propres dossiers. Si CyInstaller demande une réparation, utiliser le setup hors ligne obtenu auprès du canal de distribution de confiance.

## Assistants dans Studio {#assistants}

### Connecter le tchat intégré {#chat}

```steps
{
  "items": [
    {
      "title": "Essayer la démo locale",
      "body": "Ouvrir **Tchat**, puis **Fournisseurs**. Sélectionner **Démo Markdown (sans IA)** et cliquer sur **Connecter / Nouveau tchat**.",
      "result": "Vous pouvez envoyer un message et essayer les commandes du tchat en local."
    },
    {
      "title": "Choisir un fournisseur IA",
      "body": "Cliquer sur **Détecter les fournisseurs** ou choisir un fournisseur manuellement. Utiliser une CLI déjà connectée, une clé API configurée dans une variable d’environnement ou l’adresse d’un service de modèles local démarré. Si Studio propose une liste, choisir un modèle et se reconnecter.",
      "result": "La réponse s’affiche au fil de sa génération. **Arrêter** interrompt la réponse en cours.",
      "troubleshooting": "Vérifier la connexion du fournisseur, l’adresse ou la variable de clé API, puis se reconnecter."
    },
    {
      "title": "Utiliser les outils de Studio",
      "body": "Avec un fournisseur compatible, laisser **Donner à ce tchat accès aux outils de Studio** coché lors de la connexion. Demander une inspection ou une conversion et donner les chemins utiles. Examiner la demande et choisir **Exécuter la demande** ou **Refuser**.",
      "result": "L’assistant reçoit un ID pour suivre la demande. Approuver uniquement les plugins de confiance."
    }
  ]
}
```

Activer **Enregistrer l’historique sur cet ordinateur** avant de se connecter pour conserver chaque échange. Pour reprendre le tchat, sélectionner le même fournisseur, saisir l’**ID de l’historique** enregistré et choisir **Restaurer le tchat enregistré**.

### Connecter un client MCP externe {#mcp}

Pour un assistant externe sur la même machine, ouvrir **Assistants externes (MCP)**, choisir un profil et démarrer le serveur. **Copier la connexion MCP** fournit l’adresse locale. Pour un profil à jeton, la copie contient aussi l’en-tête Bearer.

| Profil | Jeton Bearer | Confirmation des inspections et conversions |
| --- | --- | --- |
| **Free** (par défaut) | Non | Non |
| **Local contrôlé** | Non | Oui |
| **Jeton seul** | Oui | Non |
| **Protégé** | Oui | Oui |

CyMCPHub peut identifier le serveur actif via `/.well-known/cymcp`, même si le profil exige un jeton pour appeler les outils.

Le serveur est arrêté au démarrage de Studio. L’arrêter avant de changer de profil. Studio mémorise le choix dans `Studio.ini` sous `mcp_access_profile`. Les préférences sans profil utilisent Free. Le serveur écoute sur `127.0.0.1` pour les processus de la même machine. Garder les jetons privés et recopier la connexion après un redémarrage.

| Outil | Fonction accessible à l’assistant |
| --- | --- |
| `list_formats` | Lire les formats d’inspection et les directions de conversion disponibles sur cette plateforme. |
| `inspect_plugin` | Demander les métadonnées et le nombre de bus audio et de paramètres d’un fichier, d’un bundle ou d’un script JSFX. |
| `convert_plugin` | Demander un wrapper compilé. Fournir les formats source et cible, un chemin d’entrée absolu et un nouveau dossier de sortie absolu. Les champs facultatifs sélectionnent un ID de plugin, un nom de wrapper, un dossier de ressources ou un identifiant de bundle Apple. |
| `get_job` | Suivre une demande par ID et lire son résultat, son erreur ou le journal de compilation. |

### Périmètre des outils MCP {#assistant-scope}

Les inspections et conversions renvoient immédiatement un ID de tâche. Appeler `get_job` pour lire l’état final ou le journal de compilation. Une conversion réussie produit les mêmes fichiers que le bouton **Convertir**.

Studio valide les arguments dans chaque profil. Le tchat intégré et les profils qui demandent une confirmation affichent la demande avant son exécution. **Refuser** laisse l’entrée et la destination intactes. Une tâche de conversion ne peut être ni annulée ni reprise. Les huit derniers résultats de tâches restent accessibles pendant la session Studio.

Les clients externes utilisent les outils publiés par Studio. Le choix des fichiers, l’ouverture de dossiers et les réglages d’apparence restent dans l’interface de Studio. Pour automatiser avec la CLI, voir [Appeler les outils de Studio](doc:cli#tools).
