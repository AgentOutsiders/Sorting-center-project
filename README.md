<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                         LANGUAGE                                          | -->
<!-- |-------------------------------------------------------------------------------------------| -->
<div align="right">
  <a href="README.md">
    <img src="https://img.shields.io/badge/🇫🇷 Français-1e3a5f?style=for-the-badge" alt="Français"/>
  </a>
  <a href="README.en.md">
    <img src="https://img.shields.io/badge/🇬🇧 English-555555?style=for-the-badge" alt="English"/>
  </a>
</div>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                          HEADER                                           | -->
<!-- |-------------------------------------------------------------------------------------------| -->
<h1 align="left">📦 Sorting Center Project</h1>

<p align="justify">
Ce projet est une simulation en C du fonctionnement simplifié d'un centre de tri de colis, développée en trinôme dans le cadre de la SAÉ système. Le centre reçoit des colis, les valide, les dirige vers trois zones de destination qui travaillent en parallèle, puis tient à jour les statistiques de chaque zone et du centre.
</p>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                    TECHNOLOGIES                                           | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## Technologies utilisées

![C](https://img.shields.io/badge/C-00599C?logo=c&logoColor=white&style=for-the-badge) ![Linux](https://img.shields.io/badge/Linux-FCC624?logo=linux&logoColor=black&style=for-the-badge) ![HTML5](https://img.shields.io/badge/HTML5-E34F26?logo=html5&logoColor=white&style=for-the-badge) ![CSS3](https://img.shields.io/badge/CSS3-1572B6?logo=css3&logoColor=white&style=for-the-badge) ![Visual Studio Code](https://img.shields.io/badge/Visual%20Studio%20Code-007ACC?logo=visualstudiocode&logoColor=white&style=for-the-badge) ![Git](https://img.shields.io/badge/Git-F05032?logo=git&logoColor=white&style=for-the-badge) ![GitHub](https://img.shields.io/badge/GitHub-181717?logo=github&logoColor=white&style=for-the-badge) ![Make](https://img.shields.io/badge/Make-427819?logo=gnu&logoColor=white&style=for-the-badge)

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                       À PROPOS                                            | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## À propos du projet

<p align="justify">
Chaque colis possède un identifiant unique, une zone de destination parmi A, B et C, et un poids en kilogrammes. L'utilisateur signale l'arrivée des colis depuis le terminal. Chaque colis est validé, c'est-à-dire que le format de la commande est vérifié, que l'identifiant ne doit jamais avoir été utilisé, que la zone doit exister et que le poids doit être strictement positif, puis il est dirigé vers sa zone. Une commande invalide affiche une erreur sans arrêter le programme, et le centre s'arrête automatiquement après 20 colis valides ou à la demande de l'utilisateur.
</p>

<p align="justify">
Le centre est composé de trois processus lancés en chaîne. Le processus main lit les commandes de l'utilisateur et les transmet au processus de tri. Celui-ci repose sur six threads : un thread principal, un thread de tri et de routage, un thread par zone et un thread de supervision qui tient à jour l'état global du centre. Enfin, le processus d'affichage présente l'état du centre dans le terminal sous forme de cadres colorés, enregistre chaque colis dans un journal séparé par sessions, et génère un tableau de bord web mis à jour en direct.
</p>

<p align="justify">
L'ensemble est développé en C avec les appels système POSIX et la bibliothèque POSIX Threads. Les processus et les threads communiquent par pipes nommés, pipes anonymes et signaux. Le tableau de bord est une page HTML et CSS écrite directement par le processus d'affichage, sans bibliothèque supplémentaire.
</p>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                     ARCHITECTURE                                          | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## Architecture

<p align="justify">
Le tableau ci-dessous résume les différentes liaisons du centre et le mécanisme de communication utilisé pour chacune d'elles.
</p>

| Liaison | Mécanisme |
|---------|-----------|
| Processus main → processus tri | Pipe nommé |
| Thread principal → thread Tri & Routage | Pipe anonyme |
| Tri & Routage → zones A, B et C | Trois pipes anonymes, un par zone |
| Zones → Supervision | Pipe anonyme partagé |
| Supervision → processus affichage | Pipe nommé |
| Supervision → thread principal, quand l'objectif est atteint | Signal SIGUSR1 |
| Processus tri → processus affichage, pour la commande ETAT | Signal SIGUSR1 |
| Processus tri → processus main et affichage, pour l'arrêt | Signal SIGTERM |

**Schéma de l'architecture :**

<div align="center">
  <img src="docs/images/image.png" alt="Schéma de l'architecture" width="800"/>
</div>
<br>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                        APERÇU                                             | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## 📸 Aperçu

**Image du traitement d'un colis dans le terminal :**
<div align="center">
  <img src="docs/images/image1.png" alt="Traitement d'un colis" width="400"/>
</div>
<br>

**Image de la commande ETAT :**
<div align="center">
  <img src="docs/images/image2.png" alt="Commande ETAT" width="400"/>
</div>
<br>

**Image des erreurs de saisie :**
<div align="center">
  <img src="docs/images/image3.png" alt="Erreurs de saisie" width="400"/>
</div>
<br>

**Image du tableau de bord web :**
<div align="center">
  <img src="docs/images/image4.png" alt="Tableau de bord web" width="800"/>
</div>
<br>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                        UTILISATION                                        | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## 🚀 Lancer le projet

<p align="justify">
<b>Centre de tri :</b> Le projet nécessite GCC, Make et un système Linux. Pour le lancer, il faut se placer à la racine du projet, le compiler avec la commande make, puis exécuter ./bin/main. Le programme doit toujours être lancé depuis la racine du projet, car les processus se lancent entre eux via le dossier bin. La commande make clean supprime les fichiers générés par la compilation.
</p>

```sh
make
./bin/main
```

<p align="justify">
<b>Commandes :</b> Une fois le centre lancé, les commandes se saisissent après l'invite &gt;.
</p>

| Commande | Description |
|----------|-------------|
| COLIS &lt;id&gt; &lt;destination&gt; &lt;poids&gt; | Signale l'arrivée d'un colis, par exemple COLIS 1 A 2.4 |
| ETAT | Affiche l'état actuel du centre et de chaque zone |
| QUIT | Arrête proprement le centre de tri |

<p align="justify">
<b>Journal et tableau de bord :</b> Le journal des colis se trouve dans le fichier logs/packages.log. Pour suivre le centre en direct, il faut ouvrir le dossier du projet dans Visual Studio Code, puis lancer le fichier web/dashboard.html avec l'extension Live Server en cliquant sur le bouton Go Live en bas à droite de l'éditeur. La page se met à jour à chaque colis traité.
</p>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                    STRUCTURE DU PROJET                                    | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## 📁 Structure du projet

```text
Sorting-center-project/
├── bin/                      # Exécutables générés
├── build/                    # Fichiers objets générés
├── docs/                     # Rapport et images du README
├── include/                  # En-têtes : structures partagées et affichage en cadre
├── logs/                     # Journal des colis traités
├── projectInstructions/      # Sujet du projet
├── src/
│   ├── main.c                # Processus main : saisie des commandes
│   ├── sorting.c             # Processus tri : routage, zones et supervision
│   ├── display.c             # Processus affichage : terminal, journal et page web
│   └── box.c                 # Fonctions d'affichage en cadre
├── web/                      # Tableau de bord web : HTML, CSS et images
├── LICENSE
├── Makefile
├── README.md
└── README.en.md
```

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                       LIMITATIONS                                         | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## Limitations connues

<p align="justify">
Le programme doit être lancé depuis la racine du projet, sans quoi les processus ne se trouvent pas entre eux. Le tableau de bord web ne se recharge automatiquement qu'avec l'extension Live Server : ouvert directement dans un navigateur, il faut actualiser la page manuellement pour voir les nouvelles valeurs. Enfin, interrompre le programme avec Ctrl+C plutôt qu'avec la commande QUIT arrête les processus sans passer par l'arrêt propre, et peut laisser les pipes nommés sur le disque.
</p>

<!-- |-------------------------------------------------------------------------------------------| -->
<!-- |                                       CONTRIBUTEURS                                       | -->
<!-- |-------------------------------------------------------------------------------------------| -->
## 👥 Contributeurs

Travail réalisé en trinôme dans le cadre de la SAÉ système à l'IUT Robert Schuman.

<div align="center">

[![rmax3iu](https://img.shields.io/badge/rmax3iu-1e3a5f?style=for-the-badge&logo=github&logoColor=white)](https://github.com/rmax3iu)
[![AgentOutsiders](https://img.shields.io/badge/AgentOutsiders-1e3a5f?style=for-the-badge&logo=github&logoColor=white)](https://github.com/AgentOutsiders)
[![yherlin67](https://img.shields.io/badge/yherlin67-1e3a5f?style=for-the-badge&logo=github&logoColor=white)](https://github.com/yherlin67)

</div>