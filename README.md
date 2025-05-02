# Planificateur de Révisions

Une application simple avec interface graphique et mode console pour gérer et planifier des sessions d'étude. Ce projet utilise la bibliothèque `raygui` pour l'interface graphique et propose des fonctionnalités comme l'ajout, la modification, la suppression, la recherche et le tri des sessions d'étude.

## Fonctionnalités

- **Ajouter des sessions** : Ajoutez de nouvelles sessions d'étude avec des détails comme la matière, la date, la durée et la priorité.
- **Modifier des sessions** : Modifiez les sessions existantes.
- **Supprimer des sessions** : Supprimez des sessions du planificateur.
- **Rechercher des sessions** : Recherchez des sessions par matière ou date.
- **Trier les sessions** : Triez les sessions par priorité ou date.
- **Sauvegarder/Charger** : Sauvegardez le planificateur dans un fichier et chargez-le ultérieurement.
- **Modes Console et GUI** : Exécutez l'application en mode console ou en mode GUI.

## Prérequis

- **raylib** : La bibliothèque `raylib` est utilisée pour le rendu graphique. Téléchargez-la depuis [le site officiel de raylib](https://www.raylib.com/).
- **raygui.h** : Le fichier `raygui.h` est inclus dans ce dépôt. Assurez-vous qu'il se trouve dans le même répertoire que les fichiers source.

## Installation

1. Clonez le dépôt :
    ```bash
    git clone https://github.com/your-username/your-repo-name.git
    cd your-repo-name
    ```

2. Installez raylib :
    - Téléchargez et installez raylib depuis [le site officiel de raylib](https://www.raylib.com/).
    - Configurez correctement les chemins d'inclusion et de bibliothèque de raylib.

3. Compilez le projet :
    ```bash
    gcc -o planner main1.c gui1.c -I"C:/raylib/raylib/src" -L"C:/raylib/raylib/src" -lraylib -lopengl32 -lgdi32 -lwinmm
    ```

## Utilisation

- **Mode GUI** : Pour exécuter l'application en mode GUI :
  ```bash
  .\planner.exe
  ```

- **Mode Console** : Pour exécuter l'application en mode console :
  ```bash
  .\planner.exe --console
  ```

## Structure des fichiers

```
.
├── main1.c          # Point d'entrée principal de l'application
├── gui1.c           # Implémentation de l'interface graphique avec raygui
├── planner.h        # Fichier d'en-tête partagé pour les variables globales et les déclarations de fonctions
├── raygui.h         # Fichier d'en-tête de la bibliothèque raygui
├── README.md        # Documentation du projet
```

## Dépendances

- **raylib** : Utilisé pour le rendu de l'interface graphique.
- **raygui** : Une bibliothèque GUI simple et facile à utiliser en mode immédiat.

## Comment contribuer

1. Forkez le dépôt.
2. Créez une nouvelle branche :
    ```bash
    git checkout -b feature-name
    ```
3. Apportez vos modifications et validez-les :
    ```bash
    git commit -m "Ajout de feature-name"
    ```
4. Poussez vos modifications sur votre fork :
    ```bash
    git push origin feature-name
    ```
5. Créez une pull request.

## Licence

Ce projet est sous licence zlib/libpng. Consultez le fichier `raygui.h` pour plus de détails.

Profitez de la planification de vos sessions d'étude !
