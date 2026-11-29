---
id: troubleshooting
title: Dépannage
description: Résoudre les problèmes de compilation, de chargement, d’assistant, de mise à jour et d’aide hors ligne.
section: Aide
order: 70
previous:
next:
sourceRevision: 1
---

Partir du symptôme observé. Quand la génération d’un wrapper échoue, le **Journal de conversion** indique l’erreur exacte.

## Studio ne compile pas le wrapper {#conversion}

| Symptôme | Vérification et correction | Résultat attendu |
| --- | --- | --- |
| CMake ou le compilateur est introuvable | Lancer `cmake --version`. Installer CMake 3.27+ et la chaîne C++ native. Sous Windows, vérifier la charge de travail C++ de bureau et le SDK Windows dans Visual Studio. Dans **Options avancées**, sélectionner l’exécutable CMake si la détection a échoué. | Le journal montre que CMake configure le projet. |
| Le dossier de destination existe déjà | Choisir un nouveau dossier hors du dossier d’entrée et de celui des ressources. Garder le résultat précédent le temps de l’essai. | Studio écrit le résultat dans le nouveau dossier. |
| La direction de conversion est indisponible | Consulter la [matrice des formats](doc:formats#matrix). Les exports AU demandent macOS, et AUv3 demande aussi Xcode. Lancer `cyclapbridge-cli capabilities` pour consulter les possibilités de la compilation actuelle. | La direction sélectionnée est disponible sur ce système. |

## Le DAW ne trouve pas ou ne charge pas le plugin {#loading}

Vérifier que le DAW accepte le format et l’architecture du wrapper. Garder ensemble le wrapper, le payload, les ressources et les notices, y compris les fichiers à l’intérieur d’un bundle. Utiliser un dossier reconnu par le DAW et relancer sa recherche. Une recherche réussie ajoute le wrapper aux plugins disponibles. Si le DAW trouve le wrapper sans pouvoir le charger, consulter son journal et vérifier [les fichiers qui composent le résultat](doc:distribution#files).

## Mon assistant ne peut pas utiliser les outils de Studio {#mcp}

Pour le tchat intégré, choisir un fournisseur compatible avec les outils et cocher **Donner à ce tchat accès aux outils de Studio** à la connexion. Pour un client externe, démarrer le [serveur MCP local](doc:studio#mcp) et copier la connexion actuelle. Si le client signale HTTP 401 avec un profil à jeton, utiliser le jeton Bearer fourni par la connexion copiée. Une connexion valide peut lister les outils de Studio.

Si une demande renvoie `awaiting_approval`, l’examiner dans Studio et choisir **Exécuter la demande**. Appeler ensuite `get_job` avec l’ID retourné pour obtenir le résultat final ou l’erreur.

## Les mises à jour sont indisponibles {#updates}

Le bouton **Mises à jour** est disponible dans une installation Windows gérée. Utiliser le setup hors ligne fourni par le canal de distribution pour créer une installation gérée ou réparer son moteur. Les mises à jour en ligne demandent des fichiers de release signés et accessibles. Voir [Mises à jour sous Windows](doc:studio#updates).

## Le manuel local est vide ou ne s’ouvre pas {#help}

Ouvrir `Documentation.html` depuis le dossier `Documentation` complet, avec `DocData` juste à côté. Dans Studio, **F1** ouvre [l’aide à la conversion](doc:studio#input) ou [l’aide aux assistants](doc:studio#assistants), selon la vue active. Le manuel doit afficher l’arbre, les deux langues et la recherche locale. Si la copie est incomplète, restaurer le dossier entier depuis le paquet de l’application.
