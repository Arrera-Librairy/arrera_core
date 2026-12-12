# Arrera Core

Bibliothèque Qt 6 (C++17) **sans interface graphique**, qui regroupe le code commun des applications **Arrera Softwares** : réglages, communication entre applications et mises à jour.

> **Projet en démarrage.** Les classes existantes ont été copiées, mais elles ne sont pas encore compilées par CMake. Le travail à faire est dans [`TODO.md`](TODO.md).

---

## Pourquoi ce projet ?

Les mêmes classes étaient copiées dans plusieurs applications (`arrera_markdown`, `Arrera-postit`, `Arrera-Interface`, `arrera_hub`…). Avec le temps, les copies sont devenues différentes, et chaque correction devait être refaite partout.

Avec `arrera_core`, ce code est écrit, corrigé et testé **à un seul endroit**.

## Sa place dans l'écosystème

| Bibliothèque | Rôle |
|---|---|
| [`Arrera_qt`](https://github.com/Arrera-Librairy/Arrera_qt) | Ce qui se voit : widgets et thèmes |
| `arrera_core` | Ce qui ne se voit pas : réglages, communication, mises à jour |

Les deux sont indépendantes : une application peut utiliser l'une, l'autre ou les deux.

---

## Contenu

| Classe | Rôle | Cible prévue |
|---|---|---|
| `CSetting` | Lire et écrire les réglages dans un fichier `config.ini` | `Arrera::Core` |
| `CArreraClient` | Connecter une application à un serveur Arrera (WebSocket) | `Arrera::Socket` |
| `CArreraServeur` | Recevoir les applications et leur envoyer des messages | `Arrera::Socket` |
| `CTigerDemon` | Vérifier si une nouvelle version est disponible | `Arrera::Update` |

Pour l'instant, seule la cible `Arrera::Core` existe, et elle ne contient que `ArreraCore::version()`. Le découpage en trois cibles évitera d'imposer Qt WebSockets et Qt Network aux applications qui n'en ont pas besoin.

Les noms des classes peuvent encore changer avant la version 1.0.0.

### Communication entre applications

1. Le client se connecte au serveur et envoie son nom : `namesoft <nom>`.
2. Le serveur associe ce nom à la connexion, ce qui lui permet d'écrire à une application précise.
3. Les messages sont du texte simple. Celui qui en reçoit un répond `Message Received`.

---

## Organisation

```text
arrera_core/
├── include/arrera_core/   en-têtes (.h)
├── src/                   code (.cpp)
├── tests/                 tests Qt Test
├── CMakeLists.txt
└── TODO.md                feuille de route
```

## Compiler et tester

Il faut CMake 3.16 ou plus, un compilateur C++17 et Qt 6 (modules Core et Test).

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Utiliser dans une application

```cmake
add_subdirectory(../arrera_core "${CMAKE_CURRENT_BINARY_DIR}/arrera_core_build")
target_link_libraries(mon_app PRIVATE Arrera::Core)
```

```cpp
#include "arrera_core/version.h"

qDebug() << ArreraCore::version();
```

---

## Règles du projet

- Aucun widget ni dépendance à `Qt::Widgets` ou `Qt::Gui`.
- Aucune dépendance à `Arrera_qt`.
- Une classe n'entre ici que si au moins deux applications l'utilisent.
- Les emplacements des fichiers de réglages ne changent pas, pour ne pas perdre ceux des utilisateurs.
