# Need for Speed™ Most Wanted (2005) · Vulkan 1.0 · R36S / Linux ARM64

[Русский](#ru) · [English](#en) · R36S / PowKiddy RGB20 Pro · Vulkan / OpenGL ES

<a id="ru"></a>

## Русский

> **Для запуска Vulkan на R36S нужна прошивка ROCKNIX с рабочим драйвером Vulkan.** Все испытания на реальном устройстве проводились на **PowKiddy RGB20 Pro с ROCKNIX**. На самой R36S сборку не тестировали.

**[Скачать порт 1.0 и проверку файлов](https://github.com/arslanov-studio/NFSMW-R36S-Vulkan/releases/download/v1.0/NFSMW-R36S-Vulkan-1.0.zip)** · [Скачать утилиту проверки для ПК](https://github.com/arslanov-studio/NFSMW-R36S-Vulkan/releases/download/v1.0/NFSMW-Check.html)

Неофициальный порт для портативных консолей с 64-битным Linux. Версия 1.0 включает ядро ARM64, два графических режима, лаунчер, управление и утилиту проверки. Предыдущие версии устанавливать не нужно. **Игровые данные, `speed.exe` и `d3dx9_26.dll` в комплект не входят. Нужны оба файла и папки из вашей ПК-версии 2005 года.**

<img src="images/ru.png" width="500" alt="Главное меню лаунчера на русском языке">

### Установка

1. Скачайте `NFSMW-R36S-Vulkan-1.0.zip` из релиза. Распакуйте содержимое прямо в папку `ports` на карте памяти. На ROCKNIX это обычно `/storage/roms/ports/`. Рядом должны лежать `NFSMW 1.0.sh` и папка `nfsmw-vk`. Если обновляетесь с 0.9.x, сделайте резервную копию сохранений, объедините папки и запускайте новый пункт **NFSMW 1.0**.
2. На ПК откройте `nfsmw-vk/NFSMW-Check.html` в современном браузере. Перетащите в окно оба файла. Утилита работает локально, ничего не запускает и не отправляет в сеть. Для обоих файлов нужен результат **Совместим**. Проверка подтверждает совпадение версии. Источник файлов выбирайте самостоятельно из доверенных копий.
3. Скопируйте **содержимое** своей установки игры, перечисленное ниже, в `ports/nfsmw-vk/gamedata/`. Не создавайте внутри ещё одну папку с названием игры.
4. Откройте **Ports → NFSMW 1.0**. Выберите язык стрелками и нажмите **Start**. Нажмите по очереди физические **A, B, X, Y** по надписям на корпусе. **Start** пропускает калибровку.
5. Для первого запуска попробуйте **Vulkan · 480 × 360 · дальность 220**. Нажмите **Start** в главном меню. На подготовку исполняемой копии и кеша может уйти время. Оставьте для них около 600 МБ свободного места сверх самой игры.

### Содержимое gamedata

| Что скопировать | Где взять |
|---|---|
| `speed.exe` | Корневая папка совместимой ПК-версии Most Wanted (2005). Демо и игра 2012 года не подходят. |
| `d3dx9_26.dll` | Нужна **32-битная x86** DLL. В Windows x64 проверьте `C:\Windows\SysWOW64\d3dx9_26.dll`, в 32-битной Windows — `C:\Windows\System32\d3dx9_26.dll`. Если Windows установлена на другом диске, используйте `%WINDIR%`. |
| `CARS`, `FRONTEND`, `GLOBAL`, `LANGUAGES`, `NIS`, `SOUND`, `TRACKS` | Скопируйте все семь папок целиком с подпапками из каталога игры. |
| `MOVIES` | Скопируйте для просмотра роликов. Если папки нет, оставьте «Пропускать». |
| `CREDITS`, `SUBTITLES` | Скопируйте, если они есть в вашей установке. |

Если DLL отсутствует, проверьте каталог самой игры или установите на ПК [DirectX End-User Runtimes (June 2010) от Microsoft](https://www.microsoft.com/en-us/download/details.aspx?id=8109). [Почему 32-битная DLL хранится в SysWOW64](https://learn.microsoft.com/en-us/windows/win32/winprog64/file-system-redirector). Копируйте файл на карту, оставив системный оригинал на месте.

| Файл | Размер в байтах | SHA-256 |
|---|---:|---|
| `speed.exe` | 6 029 312 | `80774c2e5d619b4f120b48d4462896fd504c263399d203a238769cffde1d253c` |
| `d3dx9_26.dll` | 2 297 552 | `8ea96fe01c3c86a36fcb3795ae03eb12034003e335ef475571efaeda17c5bc78` |

По неподтверждённым сведениям, совместимый EXE встречался в сборке, известной как «CRACK 1.3». Установить происхождение файла по этой маркировке не удалось. Ориентируйтесь на SHA-256. Одинаковый размер или пометка «1.3» не гарантируют совместимость.

Лаунчер проверяет файлы до запуска. Если стандартное имя свободно, он ищет точное совпадение среди `speed*.exe` и `d3dx9_26*.dll` в корне `gamedata` и создаёт копию с нужным именем. Если файл под стандартным именем не подходит, запуск остановится. Сохраните его отдельно, затем скопируйте совместимый файл.

### Настройки лаунчера

Стрелками ↑ ↓ выберите строку. Стрелками ← → меняйте значение. **A** открывает выбранный раздел, **B** возвращает назад или сохраняет настройки и закрывает главное меню. **Start** в главном меню сохраняет настройки и запускает игру.

| Настройка | Что можно изменить |
|---|---|
| Графика | Vulkan через адаптированный DXVK Native или OpenGL ES. Если Vulkan не запускается, выберите OpenGL ES вручную. |
| Дальность | От 100 до 400 с шагом 10. Больше значение — дальше видны объекты и выше нагрузка. |
| Разрешение | 12 вариантов внутреннего рендеринга 4∶3 от 320 × 240 до 1024 × 768. |
| Видеоролики | «Пропускать» по умолчанию или «PAL / NTSC». При наличии подходящего кеша ускорение ARM NEON включается автоматически. |
| Управление | Отдельные назначения для гонки и игрового меню. Проверка кнопок, калибровка и сброс выбранной вкладки. |
| Язык лаунчера | Русский или English. Язык самой игры не меняется. |

**Если игре не хватает скорости**, сначала уменьшите разрешение с 480 × 360 до 416 × 312 или 384 × 288. Затем попробуйте дальность 200 и 180. При слишком близком появлении объектов верните дальность к 220 и оставьте сниженное разрешение. Сравните оба режима на одной трассе. Ограничение — 30 кадров/с. Фактическая частота зависит от сцены и драйвера.

### Управление по умолчанию

| Кнопка | Гонка и свободная езда | Игровое меню |
|---|---|---|
| Левый стик ← → | Плавное руление | Влево / вправо |
| Левый стик ↑ ↓ | Газ / тормоз, задний ход | Вверх / вниз |
| Крестовина ← → | Руль влево / вправо | Влево / вправо |
| Крестовина ↑ ↓ | Газ / тормоз, задний ход | Вверх / вниз |
| A / B | Газ / тормоз, задний ход | Подтвердить / назад |
| X / Y | Посмотреть назад / сменить камеру | Пробел / Backspace |
| L1 / R1 | Передача выше / ниже | 1 / 2 |
| L2 / R2 | Закись азота / ручник | Tab / Shift |
| L3 | Удерживать 0,6 с для возврата на дорогу | Свободно |
| R3 | Замедление времени | Свободно |
| Правый стик ↑ ↓ | Карта / отдалить камеру | Вверх / вниз |
| Правый стик ← → | Чёрный список / SMS | Влево / вправо |
| Select / Start | Esc (пауза) / Enter | Назад / подтвердить |
| Select + Start | Выйти из игры | Выйти из игры |

Для ручного переключения передач выберите механическую коробку в игре. Карта, SMS и чёрный список доступны по ситуации в карьере. Раскладка рассчитана на стандартные клавиши ПК-версии.

### Как переназначить кнопки

1. Откройте **Управление**. **L1** выбирает вкладку гонки, **R1** — меню игры.
2. Выберите одну из 24 кнопок и направлений, включая каждый из четырёх отклонений обоих стиков и крестовины. Нажмите **A**. Стрелки ↑ ↓ листают действия, ← → переходят между группами, **L1 / R1** листают страницы. **A** подтверждает, **B** отменяет.
3. Можно назначить одно действие нескольким кнопкам, выбрать букву A–Z, цифру 0–9 или снять назначение. В списке кнопок ← → меняют действие без открытия подменю.
4. **X** открывает тест кнопок. **Select + Start** возвращает из теста. **Y** повторяет калибровку. **Select**, затем **A** восстанавливают значения активной вкладки. **B** отменяет сброс.

Плавное руление работает при стандартной паре «Руль влево / вправо» на левом стике. Газ и тормоз на стике цифровые. Навигация лаунчера и сочетание выхода фиксированы, чтобы после любой перенастройки можно было вернуться в настройки.

### Что сделано в этой сборке

- Добавлен выбор между OpenGL ES и Vulkan. Для Vulkan адаптированы вывод через SDL2, обработка текстур и кеширование графических конвейеров. Профиль производительности снижает нагрузку от теней, отражений и сглаживания.
- Создан двуязычный лаунчер с сохранением профиля. Добавлены раздельные раскладки гонки и меню, калибровка и проверка кнопок.
- Добавлены поиск пар PAL / NTSC, ускорение декодирования VP6 на ARM NEON, упреждающее чтение до 2 МБ видео и оптимизация обработки стереозвука.
- Публичный пакет проверяет локальные файлы пользователя. Проверка совместимости доступна и на ПК, и на консоли.

### Совместимость и диагностика

Целевые устройства — R36S и аналогичные консоли с 64-битным Linux. Нужны Bash, SDL2 с поддержкой геймпада, OpenGL ES и glibc 2.34 или новее. Для Vulkan нужны glibc 2.36 или новее, загрузчик Vulkan и рабочий драйвер. На старых прошивках проверьте версию командой `getconf GNU_LIBC_VERSION`. В роликах возможны редкие рывки и потрескивание звука. Если они мешают, выберите «Пропускать».

После выхода из игры смотрите `ports/nfsmw-vk/mw09-report.txt`. Предыдущий запуск — `mw09-previous.txt`, подробный журнал — `mw09/game.log` в той же папке порта. Настройки находятся в `mw09/profile.cfg`, `mw09/language.cfg` и `mw09/movies.cfg`. Номер папки сохранён для совместимости с 0.9.x. Для сообщения об ошибке укажите устройство, прошивку, графический режим, разрешение и дальность. Удалите личные данные из журнала перед публикацией.

Благодарности — [исходная рекомпиляция](https://github.com/codepdbh/nfsmwpc-recompiled), [базовая сборка R36S](https://github.com/urhate/asd), [инфраструктура R36S](https://github.com/manuelpllull/nfsu2-recompiled-r36s), [pcrecomp](https://github.com/sp00nznet/pcrecomp), [DXVK Native](https://github.com/Joshua-Ashton/dxvk-native) и [ThirteenAG](https://github.com/ThirteenAG/WidescreenFixesPack). Авторы порта не связаны с Electronic Arts. Права на игру и товарные знаки принадлежат их владельцам.

---

<a id="en"></a>

## English

> **Vulkan on the R36S requires ROCKNIX with a working Vulkan driver for this release.** All hardware testing was done on a **PowKiddy RGB20 Pro running ROCKNIX**. The build has not been tested on a physical R36S.

**[Download the 1.0 port and file checker](https://github.com/arslanov-studio/NFSMW-R36S-Vulkan/releases/download/v1.0/NFSMW-R36S-Vulkan-1.0.zip)** · [Standalone file checker](https://github.com/arslanov-studio/NFSMW-R36S-Vulkan/releases/download/v1.0/NFSMW-Check.html)

An unofficial port for 64-bit Linux handhelds. The full package includes the ARM64 runtime, both renderers, a launcher, controller support and an offline file checker. No previous version is required. **Supply both `speed.exe` and `d3dx9_26.dll`, plus the game folders from your own 2005 PC installation. These files are not bundled.**

<img src="images/home.png" width="500" alt="English launcher home screen">

### Installation

1. Download `NFSMW-R36S-Vulkan-1.0.zip` from the release. Extract its contents directly into `ports` on the SD card, usually `/storage/roms/ports/` on ROCKNIX. You should see `NFSMW 1.0.sh` next to the `nfsmw-vk` folder. If upgrading from 0.9.x, back up your saves, merge the folders and use the new **NFSMW 1.0** entry.
2. Open `nfsmw-vk/NFSMW-Check.html` in a modern desktop browser. Drop both files into the window. Both should say **Compatible**. The checker reads files locally without running or uploading them. A matching hash confirms the build. Only use files from trusted sources.
3. Copy the items below directly into `ports/nfsmw-vk/gamedata/`. Avoid an extra folder named after the game.
4. Open **Ports → NFSMW 1.0**. Use ↑ ↓ to choose your launcher language and press **Start**. Press the physical **A, B, X, Y** buttons in order, following the labels on the case. **Start** skips calibration.
5. Try **Vulkan · 480 × 360 · draw distance 220** first. Press **Start** on the main screen. Initial preparation of the runtime and cache can take a while. Leave around 600 MB free in addition to the game files.

### What goes in gamedata

| Required item | Source |
|---|---|
| `speed.exe` | The root of a compatible Most Wanted (2005) PC installation. The demo and the 2012 game are incompatible. |
| `d3dx9_26.dll` | Use the **32-bit x86** DLL. Check `C:\Windows\SysWOW64\d3dx9_26.dll` on x64 Windows, or `C:\Windows\System32\d3dx9_26.dll` on 32-bit Windows. Use `%WINDIR%` if Windows is installed elsewhere. |
| `CARS`, `FRONTEND`, `GLOBAL`, `LANGUAGES`, `NIS`, `SOUND`, `TRACKS` | Copy all seven directories and their contents from the PC game. |
| `MOVIES` | Required for video playback. Keep Videos set to Skip if this folder is missing. |
| `CREDITS`, `SUBTITLES` | Copy these if present in your installation. |

If the DLL is missing, check the game folder or install the official [Microsoft DirectX End-User Runtimes (June 2010)](https://www.microsoft.com/en-us/download/details.aspx?id=8109) on your PC. [Why the x86 DLL is in SysWOW64](https://learn.microsoft.com/en-us/windows/win32/winprog64/file-system-redirector). Copy the file to your card and leave the system copy in place.

| File | Bytes | SHA-256 |
|---|---:|---|
| `speed.exe` | 6,029,312 | `80774c2e5d619b4f120b48d4462896fd504c263399d203a238769cffde1d253c` |
| `d3dx9_26.dll` | 2,297,552 | `8ea96fe01c3c86a36fcb3795ae03eb12034003e335ef475571efaeda17c5bc78` |

There is an unverified claim that the matching executable appeared in a build labelled “CRACK 1.3”. Its origin has not been confirmed. Use the SHA-256 above. A matching size or a “1.3” label alone does not establish compatibility.

If a standard filename is missing, the launcher looks for an exact match among `speed*.exe` and `d3dx9_26*.dll` in the root of `gamedata` and creates a copy with the expected name. If an incompatible file already occupies that name, launching stops. Back up that file separately before copying a compatible one.

### Launcher settings

Use ↑ ↓ to highlight a row and ← → to change its value. **A** opens a section. **B** goes back or saves and closes the main menu. **Start** on the main screen saves and launches the game.

| Setting | Options |
|---|---|
| Renderer | Vulkan using an adapted DXVK Native build, or OpenGL ES. If Vulkan fails, select OpenGL ES manually. |
| Draw distance | 100–400 in steps of 10. Higher values show more distant objects and increase the workload. |
| Resolution | 12 internal 4∶3 render resolutions from 320 × 240 to 1024 × 768. |
| Videos | Skip by default, or PAL / NTSC. ARM NEON acceleration is automatic when the video runtime cache is available. |
| Controls | Independent driving and in-game menu mappings, button test, calibration and per-tab reset. |
| Launcher language | English or Russian. Does not change the game language. |

**For better performance**, lower the resolution from 480 × 360 to 416 × 312 or 384 × 288 first. Then try draw distance 200 or 180. If scenery appears too close to your car, return to 220 and keep the lower resolution. Compare both renderers on the same route. The frame cap is 30 FPS. Actual performance depends on the scene and driver.

### Default controls

| Input | Driving and free roam | In-game menus |
|---|---|---|
| Left stick ← → | Analog steering | Left / right |
| Left stick ↑ ↓ | Accelerate / brake or reverse | Up / down |
| D-pad ← → | Steer left / right | Left / right |
| D-pad ↑ ↓ | Accelerate / brake or reverse | Up / down |
| A / B | Accelerate / brake or reverse | Confirm / back |
| X / Y | Look back / change camera | Space / Backspace |
| L1 / R1 | Shift up / down | 1 / 2 |
| L2 / R2 | Nitrous / handbrake | Tab / Shift |
| L3 | Hold for 0.6 s to reset the car | Unassigned |
| R3 | Speedbreaker | Unassigned |
| Right stick ↑ ↓ | Map / pull camera back | Up / down |
| Right stick ← → | Blacklist / SMS | Left / right |
| Select / Start | Esc (pause) / Enter | Back / confirm |
| Select + Start | Exit game | Exit game |

Choose manual transmission in the game to shift gears yourself. Map, Blacklist and SMS depend on career context. The bindings assume the original PC keyboard defaults.

### Remapping

1. Open **Controls**. **L1** selects Driving and **R1** selects Game menus.
2. Highlight one of 24 inputs, including each direction of the D-pad and both sticks. Press **A**. Use ↑ ↓ to browse actions, ← → for categories and **L1 / R1** for pages. Press **A** to apply or **B** to cancel.
3. Duplicate bindings, A–Z, 0–9 and unassigned inputs are supported. On the input list, ← → cycle actions directly.
4. **X** opens the input test. **Select + Start** returns from the test. **Y** repeats calibration. **Select** followed by **A** resets the active tab. **B** cancels the reset.

Analog steering requires the default left/right steering pair on the left stick. Stick acceleration and braking are digital. Launcher navigation and the exit shortcut remain fixed so you can always recover from an inconvenient layout.

### Changes in this build

- Added a choice of OpenGL ES or Vulkan. Adapted SDL2 presentation, texture handling and pipeline caching for Vulkan. Reduced shadow, reflection and antialiasing costs.
- Built a bilingual launcher with saved profiles, separate driving and menu mappings, a button test and calibration.
- Added matching PAL / NTSC filenames, ARM NEON VP6 decoding optimizations, up to 2 MB of video read-ahead and faster stereo processing.
- Added local checks on the handheld and an offline compatibility checker for the PC.

### Compatibility and support

Targets R36S-class Linux ARM64 handhelds. Requires Bash, SDL2 with controller support, OpenGL ES and glibc 2.34 or newer. Vulkan needs glibc 2.36 or newer, the Vulkan loader and a working driver. Check older firmware with `getconf GNU_LIBC_VERSION`. Occasional video stutter or audio crackle may remain. Choose Skip if necessary.

After exiting, see `ports/nfsmw-vk/mw09-report.txt`. The previous report is `mw09-previous.txt` and the detailed log is `mw09/game.log` inside the port folder. Settings are stored in `mw09/profile.cfg`, `mw09/language.cfg` and `mw09/movies.cfg`. The directory name preserves 0.9.x compatibility. When reporting issues, include device, firmware, renderer, resolution and draw distance. Remove personal information from logs before sharing them.

Credits go to the [original recompilation](https://github.com/codepdbh/nfsmwpc-recompiled), [R36S base](https://github.com/urhate/asd), [R36S infrastructure](https://github.com/manuelpllull/nfsu2-recompiled-r36s), [pcrecomp](https://github.com/sp00nznet/pcrecomp), [DXVK Native](https://github.com/Joshua-Ashton/dxvk-native) and [ThirteenAG](https://github.com/ThirteenAG/WidescreenFixesPack). This unofficial project is unaffiliated with Electronic Arts. The game and trademarks belong to their respective owners.
