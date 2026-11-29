---
id: quickstart
title: Créer un premier wrapper
description: Convertir un petit effet JSFX stéréo en CLAP et le retrouver dans un DAW.
section: Guide utilisateur
parent: overview
order: 5
previous: overview#getting-started
next: studio#input
sourceRevision: 1
---

Ce tutoriel compile sous Windows un wrapper CLAP pour un effet stéréo de gain. Il utilise [Studio](doc:studio). La [ligne de commande](doc:cli#convert) propose un parcours équivalent.

## Préparer l’exemple {#prepare}

Il faut Studio, CMake 3.27+, Visual Studio 2022 avec **Développement Desktop en C++** et un SDK Windows. Pour tester le chargement, utiliser un DAW compatible avec CLAP.

Enregistrer l’exemple sous `Gain.jsfx` dans un dossier de travail audio. La valeur de gain par défaut, 1, laisse les deux canaux inchangés.

```text
desc:CyBridge JSFX Gain
slider1:1<0,2,0.01>Gain
in_pin:Left
in_pin:Right
out_pin:Left
out_pin:Right
@sample
spl0 *= slider1;
spl1 *= slider1;
```

## Convertir en CLAP {#convert}

```steps
{
  "items": [
    {
      "title": "Choisir la source et la cible",
      "body": "Sélectionner **JSFX** en source et **CLAP** en cible. Sous **Plugin d’entrée**, utiliser **Fichier** pour ouvrir `Gain.jsfx`.",
      "result": "Le formulaire affiche le chemin complet de `Gain.jsfx`."
    },
    {
      "title": "Définir la destination",
      "body": "Saisir un nouveau dossier de destination hors de l’installation et choisir `BridgeGain` dans **Nom du résultat**.",
      "result": "Le chemin désigne le dossier que Studio va créer.",
      "troubleshooting": "Si le dossier existe déjà, choisir [une autre destination](doc:troubleshooting#conversion)."
    },
    {
      "title": "Compiler et ouvrir le résultat",
      "body": "Cliquer sur **Convertir**. Une fois la compilation terminée, cliquer sur **Ouvrir le résultat**.",
      "result": "Le résultat contient `BridgeGain.clap`, son payload et ses notices.",
      "troubleshooting": "Lire la première erreur du **Journal de conversion** et suivre les [vérifications de compilation](doc:troubleshooting#conversion)."
    }
  ]
}
```

## Charger l’effet dans le DAW {#load}

Conserver tous les fichiers ensemble et placer le résultat dans un dossier où le DAW recherche ses plugins CLAP. Relancer la recherche. Lorsque l’effet apparaît, l’insérer sur une piste et modifier **Gain**. À 1, le signal doit passer à son niveau d’origine. En cas de difficulté, voir [Chargement des plugins](doc:troubleshooting#loading).
