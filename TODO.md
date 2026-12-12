# TODO — Arrera Core

Feuille de route pour regrouper le code commun des applications Arrera (écosystème 2027).

## Règles du projet

- Aucun widget : pas de dépendance à `Qt::Widgets` ni à `Qt::Gui`.
- `arrera_core` et `Arrera_qt` ne dépendent pas l'un de l'autre.
- Une classe n'entre ici que si au moins deux applications l'utilisent.
- WebSockets et Network ne sont imposés qu'aux applications qui en ont besoin.

| Cible | Contenu | Dépendances |
|---|---|---|
| `Arrera::Core` | Réglages | `Qt::Core` |
| `Arrera::Socket` | Client, serveur, protocole | `Qt::Core`, `Qt::WebSockets` |
| `Arrera::Update` | Vérification des mises à jour | `Qt::Core`, `Qt::Network` |

---

## 0. Mise en place

- [x] Squelette CMake, cible `Arrera::Core` et premier test
- [x] Initialiser le dépôt Git et le remote (`Arrera-Librairy/arrera_core`)
- [ ] Faire le premier commit et le pousser
- [x] Copier les objets existants, sans modification (`.h` dans `include/arrera_core/`, `.cpp` dans `src/`) :
  - [x] `CSetting`, `CArreraClient` et `CTigerDemon` depuis `Arrera-postit` (version la plus complète)
  - [x] `CArreraServeur` depuis `Arrera-Interface`
- [ ] Les ajouter au `CMakeLists.txt` (ils ne sont pas encore compilés par le projet) :
  - [ ] `Arrera::Core` : `csetting`
  - [ ] `Arrera::Socket` : `csocketclient` et `carreraserveur`, activable par une option CMake
  - [ ] `Arrera::Update` : `ctigerdemon`, activable par une option CMake
  - [ ] Adapter les `#include` des `.cpp` (`"arrera_core/csetting.h"`, etc.)
- [ ] Choisir : garder les noms actuels ou renommer les classes et les fichiers (proposition : `ASetting`, `AArreraClient`, `AArreraServeur`, `ATigerDemon`)
- [ ] Ajouter l'installation et `find_package(arrera_core)`, sur le modèle d'`Arrera_qt`

---

## 1. Réglages — `ASetting` (remplace `CSetting`)

Copies à remplacer : `arrera_markdown`, `Arrera-postit`, `Arrera-Interface`, `Arrera-Postite`.

- [x] Reprendre `setValeur`, `getValeur`, `supprValeur`, `getSectionKeys` et `getFileCreated`
- [x] Libérer `QSettings` dans le destructeur
- [ ] **Interdire la copie** (prioritaire) : elle est encore permise, avec un risque de double libération et de crash
- [ ] Garder exactement les mêmes emplacements de fichiers, pour ne pas perdre les réglages des utilisateurs :
  - Linux et macOS : `~/.config/<nom>/config.ini`
  - Windows : `AppDataLocation/config.ini` (dépend du nom d'application Qt, pas de `<nom>`)
- [ ] Ajouter une valeur par défaut à `getValeur()`, en gardant `"error"` si elle n'est pas fournie
- [ ] Tests : écriture, lecture, suppression, clé absente, première création, relecture d'un ancien fichier

---

## 2. Client — `AArreraClient` (remplace `CArreraClient`)

Copies à remplacer : `arrera_markdown`, `Arrera-postit`, `arrera_hub`, `Arrera-Postite`.

- [x] Reprendre le client d'`Arrera-postit`
- [ ] Prévoir les différences des autres copies pour leur migration
  - `arrera_hub` et `Arrera-Postite` utilisent encore l'ancien signal `QWebSocket::error`
  - `Arrera-Postite` a ses paramètres de constructeur dans l'ordre inverse
- [ ] Décider si le client doit se reconnecter seul quand le serveur démarre après lui
- [ ] Tests : connexion, envoi du nom, réception, déconnexion, envoi sans connexion

---

## 3. Migrer les premières applications

- [ ] **`arrera_markdown`**
  - [ ] Remplacer `librairy/csetting.*` et `librairy/csocketclient.*`
  - [ ] Passer les réglages par référence dans `gui_create`, qui en garde aujourd'hui une copie
  - [ ] Vérifier que les réglages existants sont bien relus
- [ ] **`Arrera-postit`**
  - [ ] Remplacer `librairy/csetting.*` et `librairy/csocketclient.*`
- [ ] Corriger l'API selon les problèmes rencontrés, puis publier le tag `v1.0.0`

---

## 4. Protocole et serveur

Ports relevés dans le code :

| Port | Serveur | Clients |
|---|---|---|
| `6666` | `Arrera-Interface` | Assistants Python (Lynx, Gazelle…) |
| `2026` | `Arrera-Interface` | `arrera_hub`, `Arrera-postit` |
| `6780` | À confirmer (assistant) | `arrera_markdown` |

### Protocole
- [ ] Lister tous les messages échangés (`namesoft`, `Message Received`, `openfile`, `text`, `corection`, `stop`, `update_app`, `opensoft`…)
- [ ] Écrire la doc du protocole, aussi pour les assistants Python (`parreraclient.py`)
- [ ] Centraliser les commandes et les ports au lieu de les écrire dans chaque application
- [ ] Découper les messages en commande + contenu, en lisant la commande **au début** du message
  - `arrera_markdown` cherche `text` n'importe où, puis supprime toutes ses occurrences : une correction contenant « texte » est abîmée, et `openfile /…/texte.amd` serait pris pour une correction
- [ ] Choisir si `corection` est corrigé en `correction` (à changer des deux côtés en même temps)

### Serveur — `AArreraServeur` (remplace `CArreraServeur` d'`Arrera-Interface`)
- [x] Reprendre le serveur
- [ ] Écouter seulement en local (`QHostAddress::LocalHost`) : il accepte aujourd'hui les connexions de tout le réseau
  - [ ] Vérifier que `localhost` marche en IPv4 et en IPv6
- [ ] Reconnaître `namesoft` seulement au début : un message qui contient ce mot change aujourd'hui le nom du client
- [ ] Tests : client et serveur ensemble, deux clients avec le même nom, arrêt du serveur
- [ ] Migrer `Arrera-Interface` (réglages et serveur)

---

## 5. Mises à jour — `ATigerDemon` (remplace `CTigerDemon`)

Copies à remplacer : `tiger-demon` (origine), `arrera_hub`, `arrera_markdown`, `Arrera-postit`, `Arrera-Interface`, `Arrera-Postite`.

- [x] Partir de la version d'`Arrera-postit`, qui s'arrête après une erreur (celle de Markdown envoie aussi un résultat)
- [ ] Séparer la fenêtre de mise à jour, mélangée à la vérification dans `Arrera-Interface`
- [ ] Rendre la vérification asynchrone, sans `QEventLoop`, avec un délai maximum
- [ ] Tests : mise à jour disponible, version à jour, version `dev`, réseau absent, JSON invalide
- [ ] Migrer `arrera_markdown`, `Arrera-postit` et `Arrera-Interface`
- [ ] Décider du sort du dépôt `tiger-demon`

---

## 6. Migrer le reste

- [ ] **`arrera_hub`** : passer de qmake (`.pro`) à CMake, puis migrer le client et les mises à jour
- [ ] **`Arrera-Postite`** : décider si elle est remplacée par `Arrera-postit` ; si oui, ne pas la migrer
- [ ] Supprimer les anciennes copies locales dans chaque application migrée
