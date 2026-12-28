# Connectify

Connectify is a C++17 desktop social-networking coursework project. The Qt interface brings together profiles, a news feed, friend requests, messaging, notifications, and an admin dashboard. The backend manages the records and saves them locally.

## Build and launch

The Windows build uses a C++17 compiler and the matching Qt development SDK. Install Qt Widgets, Multimedia, and Multimedia Widgets, and make CMake and Ninja available in the terminal.

From the repository root, point `QTDIR` at your Qt installation and use the checked-in Ninja preset.

```powershell
$env:QTDIR = 'C:\Qt\6.x\mingw_64'
cmake --preset qt-debug
cmake --build --preset qt-debug
.\build-qt-debug\ConnectifyUI.exe
```

Run the app from the repository root to use the root `data.json` and `notifications.txt` files. See the [build and run guide](docs/BUILD_AND_RUN.md) for MinGW and MSVC alternatives and for deploying Qt DLLs.

## First session

Use a disposable account when exploring the app. In a second account, send the first a friend request. Accept it from Notifications, then exchange a direct message. Restart from the same working directory to check what was saved.

| Question | Guide |
| --- | --- |
| How does a button click reach a page handler? | [Qt signals and slots](docs/QT_SIGNALS_AND_SLOTS.md) |
| Which records survive a restart? | [Local data format](docs/DATA_FORMAT.md) |
| Why does the app fail to start on another machine? | [Troubleshooting](docs/TROUBLESHOOTING.md) |

Keep personal test records out of commits. Review changes to the local data files before staging.

## Repository layout

| Path | Role |
| --- | --- |
| [`frontend/pages/`](frontend/pages/) | Qt pages and application navigation |
| [`frontend/styles/`](frontend/styles/) and [`frontend/resources/`](frontend/resources/) | Stylesheet and application assets |
| [`backend/include/`](backend/include/) and [`backend/src/`](backend/src/) | Data models, user and post operations, messaging, notifications, and persistence |
| [`docs/`](docs/README.md) | Build, use, architecture, and evaluation guides |

Start with the [user guide](docs/USER_GUIDE.md) for app workflows or the [architecture guide](docs/ARCHITECTURE.md) for how the pages call into the backend. [MIT license](LICENSE)
