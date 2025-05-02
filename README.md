
# 📚 Planificateur de Révisions

Une application C pour gérer et planifier vos sessions d’étude, avec une **interface graphique** (GUI) utilisant `raylib`/`raygui`, ainsi qu’un **mode console**.

---

## ✨ Fonctionnalités

- ✅ Ajouter, modifier et supprimer des sessions d’étude
- 🔍 Rechercher par matière ou date
- 📅 Trier par priorité ou date
- 💾 Sauvegarder/charger les données depuis un fichier
- 🖥️ Interface graphique avec `raygui`
- 🧑‍💻 Mode console disponible en option

---

## 📁 Structure du projet

.
├── main1.c # Point d’entrée principal
├── gui1.c # Interface graphique avec raygui
├── planner.h # En-têtes partagés (structs, prototypes…)
├── raygui.h # Bibliothèque GUI utilisée (raygui)
├── README.md # Documentation du projet

---

## ⚙️ Prérequis

- [raylib](https://www.raylib.com/) installé et configuré sur votre machine
- Le fichier `raygui.h` (fourni dans le dépôt)

---

## 🛠️ Installation

1. Clonez le dépôt :
   ```bash
   git clone https://github.com/sirine-db/-Planificateur-de-R-visions.git
   cd "-Planificateur-de-R-visions"
   ```

2. Installez raylib :

Téléchargez depuis [raylib](https://www.raylib.com/)

Configurez les chemins d’inclusion et de bibliothèque (sous Windows)

3. Compilez le projet :
    ```bash
    gcc -o planner main1.c gui1.c -I"C:/raylib/raylib/src" -L"C:/raylib/raylib/src" -lraylib -lopengl32 -lgdi32 -lwinmm
    ```

---

## ▶️ Utilisation

Mode graphique (GUI) :
   ```bash
   .\planner.exe
   ```

Mode console :
   ```bash
   .\planner.exe --console
   ```

---

## 🧩 Dépendances

- raylib — moteur graphique
- raygui — interface utilisateur simple pour raylib

---

## 🤝 Contribuer

1. Forkez le dépôt.
2. Créez une branche :
   ```bash
   git checkout -b nouvelle-fonction
   ```
3. Faites vos modifications :
   ```bash
   git commit -am "Ajout d'une nouvelle fonction"
   ```
4. Poussez votre branche :
   ```bash
   git push origin nouvelle-fonction
   ```
5. Ouvrez une pull request.

---

## 📜 Licence

Projet sous licence zlib/libpng. Voir le fichier raygui.h pour plus d’informations.

---

🎓 Bonnes révisions !
Simplifiez votre planning et concentrez-vous sur ce qui compte : apprendre efficacement.
