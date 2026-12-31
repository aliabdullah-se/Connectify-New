# Connectify

![Qt Widgets · Account and feed  /  Backend · Requests and chat  /  Local storage · JSON and text](.github/images/guide.svg)

Connectify is a C++17 desktop social-networking coursework project. The Qt interface brings together profiles, a news feed, friend requests, messaging, notifications, and an admin dashboard. The backend manages the records and saves them locally.

[**Windows developer preview · Qt runtime required**](https://github.com/aliabdullah-se/Connectify-New/releases/tag/v0.1.0-preview.1) · For testing with disposable data only.

## Screenshots

<img src=".github/images/feed.png" alt="Connectify news feed with a post box, a navigation menu and two friends' posts" width="100%">

<img src=".github/images/login.png" alt="Connectify login page with username and password fields" width="560">

The accounts and posts shown are sample data.

## Build and launch

The Windows build uses a C++17 compiler and the matching Qt development SDK. Install Qt Widgets, Multimedia, and Multimedia Widgets, and make CMake and Ninja available in the terminal.

From the repository root, point `QTDIR` at your Qt installation and use the checked-in Ninja preset.

```powershell
$env:QTDIR = 'C:\Qt\6.x\mingw_64'
cmake --preset qt-debug
cmake --build --preset qt-debug
.\build-qt-debug\ConnectifyUI.exe
```

The app reads and writes `data.json` and `notifications.txt` in its working directory. See the [build and run guide](docs/BUILD_AND_RUN.md) for MinGW and MSVC alternatives and for deploying Qt DLLs.

## First session

Use a disposable account when exploring the app. In a second account, send the first a friend request. Accept it from Notifications, then exchange a direct message. Restart from the same working directory to check what was saved.

| Question | Guide |
| --- | --- |
| How does a button click reach a page handler? | [Qt signals and slots](docs/QT_SIGNALS_AND_SLOTS.md) |
| Which records survive a restart? | [Local data format](docs/DATA_FORMAT.md) |
| Why does the app fail to start on another machine? | [Troubleshooting](docs/TROUBLESHOOTING.md) |

The root ignore rules exclude both local data files.

## Trace a friend request

<img src="frontend/resources/app_icon.png" alt="Connectify application icon" width="78">

Follow `addFriendClicked` from the [search page](frontend/pages/searchpage.cpp) into [MainWindow](frontend/pages/mainwindow.cpp). The handler uses the notification system to record a pending request. The [notification page](frontend/pages/notificationpage.cpp) emits `friendRequestAccepted` when the recipient accepts. Compare that event with the [backend implementation](backend/src/notification.cpp).

**Local demo only.** Accounts are stored in plain text and administrator setup is optional. Set the environment variable `CONNECTIFY_ADMIN_PASSWORD` before launch to initialize the [local administrator](docs/FEATURES.md). Leave it unset to skip setup. Use disposable details. Run from a dedicated writable directory to keep profiles and notifications together.

## Repository layout

| Path | Role |
| --- | --- |
| [`frontend/pages/`](frontend/pages/) | Qt pages and application navigation |
| [`frontend/styles/`](frontend/styles/) and [`frontend/resources/`](frontend/resources/) | Stylesheet and application assets |
| [`backend/include/`](backend/include/) and [`backend/src/`](backend/src/) | Data models, user and post operations, messaging, notifications, and persistence |
| [`docs/`](docs/README.md) | Build, use, architecture, and evaluation guides |

Start with the [user guide](docs/USER_GUIDE.md) for app workflows or the [architecture guide](docs/ARCHITECTURE.md) for how the pages call into the backend. [MIT license](LICENSE)
