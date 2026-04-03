# Visualiseur 3D en C 🧊

Un petit moteur de rendu 3D "Wireframe" (fil de fer) écrit en C. Il permet de charger et de faire tourner des formes géométriques en 3D directement depuis des fichiers texte.

## 🛠️ Outils utilisés
* **C** (Pour les mathématiques et la logique)
* **Raylib** (Pour afficher la fenêtre et dessiner les lignes)
* **cJSON** (Pour lire les modèles 3D)

## 🚀 Comment tester le projet ?

1. Assurez-vous d'avoir installé **Raylib** et **GCC** sur votre machine.
2. Compilez le projet avec la commande :
   ```bash
   make
   ```
3. Lancez l'exécutable en lui donnant un modèle à afficher :
```bash
./3D_viz cube.json
```
(Modèles d'exemple inclus : cube.json, hearth.json, pyramide.json)
