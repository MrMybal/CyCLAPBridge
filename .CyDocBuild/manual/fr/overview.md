---
id: overview
title: CyCLAPBridge
description: Choisir un parcours de conversion ou intégrer l’hébergement de plugins à un DAW.
section: Guide utilisateur
order: 0
previous:
next: quickstart#prepare
sourceRevision: 4
---

## Commencer {#getting-started}

CyCLAPBridge permet d’utiliser un effet audio existant dans un autre format de plugin ou d’intégrer l’hébergement de plugins à un DAW. Ce manuel couvre les sources de la version 0.2.3.

| Je souhaite… | Par où commencer |
| --- | --- |
| Convertir un effet dans l’application de bureau | [Créer un premier wrapper](doc:quickstart#prepare), puis consulter les [options de conversion de Studio](doc:studio#input). |
| Inspecter ou convertir depuis un terminal | [Ligne de commande](doc:cli#inspect). |
| Vérifier les formats et plateformes pris en charge | [Matrice des formats](doc:formats#matrix). |
| Charger des plugins depuis mon DAW en C++20 | [Intégrer la bibliothèque statique](doc:library#link). |
| Comprendre pourquoi une opération a échoué | [Dépannage](doc:troubleshooting). |

## Ouvrir les outils {#tools}

Sous Windows, lancer le setup CyInstaller hors ligne pour une installation gérée. Pour une copie portable, extraire tout le paquet et lancer `CyCLAPBridgeStudio.exe` à sa racine. Conserver le dossier `Resources` à côté de l’exécutable. Le paquet contient la CLI lorsqu’elle est compilée avec l’application.

Appuyer sur **F1** pour ouvrir l’aide contextuelle. Pour la consulter séparément, ouvrir `Documentation.html` et garder le dossier `DocData` à côté. Le champ de recherche ou Ctrl+K permet d’accéder directement à une rubrique trouvée. Le sélecteur de langue fait passer le manuel du français à l’anglais et inversement.

## Comprendre le wrapper {#wrapper}

Choisir une entrée et un format cible. Le wrapper compilé présente au DAW l’API du format cible et confie le traitement audio au plugin ou au script JSFX d’origine. Le payload d’origine, les ressources et les notices accompagnent le résultat. Voir [les fichiers à conserver et à distribuer](doc:distribution#files).

```diagram
{
  "type": "flow",
  "title": "Du fichier source au plugin",
  "description": "Studio ou la CLI compile le wrapper. Le DAW charge le résultat avec son contenu associé.",
  "nodes": [
    {
      "id": "source",
      "label": "Plugin ou script",
      "x": 0,
      "y": 0
    },
    {
      "id": "conversion",
      "label": "Studio ou CLI",
      "x": 260,
      "y": 0
    },
    {
      "id": "output",
      "label": "Wrapper et payload",
      "x": 520,
      "y": 0
    }
  ],
  "edges": [
    {
      "from": "source",
      "to": "conversion"
    },
    {
      "from": "conversion",
      "to": "output"
    }
  ]
}
```

## Processus d’hébergement {#process}

Le DAW choisit où s’exécute CyCLAPBridge. Lorsqu’il héberge un plugin dans un processus de travail, il gère son cycle de vie, l’IPC, la reprise après incident et l’isolation. Les handles des plugins, les vues sur les buffers audio et les objets C++ appartiennent au processus qui les a créés. Les plugins et scripts tiers gardent leur propre comportement temps réel. Voir [le cycle de vie et la répartition du travail entre threads](doc:library#lifecycle).

## Applications par plateforme {#platforms}

Studio est validé sous Windows x64. La compilation Linux produit `CyCLAPBridgeStudio` et la version macOS préparée utilise `CyCLAPBridgeStudio.app`. La validation native sous Linux et macOS reste à faire. Sur macOS, le bundle contient le manuel et les composants de conversion dans `Contents/Resources/CyCLAPBridge`. L’installation développeur fournit séparément la bibliothèque statique et les en-têtes.

L’application demande un contexte OpenGL de bureau. La compilation d’un wrapper demande aussi CMake 3.27+ et un compilateur C++20 natif. Consulter [les prérequis Windows et l’exemple](doc:quickstart#prepare).
