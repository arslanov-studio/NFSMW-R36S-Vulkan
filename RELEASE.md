## Русский

> **Для запуска Vulkan на R36S нужна прошивка ROCKNIX с рабочим драйвером Vulkan.** Все испытания на реальном устройстве проводились на **PowKiddy RGB20 Pro с ROCKNIX**. На самой R36S сборку не тестировали.

Полная сборка 1.0 для Linux ARM64. Скачайте **NFSMW-R36S-Vulkan-1.0.zip** в разделе Assets. Утилита проверки уже внутри. Исходники GitHub не заменяют архив для консоли.

1. Распакуйте в `ports`.
2. Проверьте **оба** файла ПК-версии 2005 года программой `NFSMW-Check.html` и скопируйте их вместе с игровыми папками в `ports/nfsmw-vk/gamedata/`. Игра, EXE и DLL в архив не входят.
3. Запустите **NFSMW 1.0**. Начните с Vulkan, 480 × 360 и дальности 220. В лаунчере доступны OpenGL ES, настройка обоих стиков, кнопок и крестовины, а также просмотр или пропуск роликов.

[Файлы, контрольные суммы и управление](https://github.com/arslanov-studio/NFSMW-R36S-Vulkan#ru)

## English

> **Vulkan on the R36S requires ROCKNIX with a working Vulkan driver for this release.** All hardware testing was done on a **PowKiddy RGB20 Pro running ROCKNIX**. The build has not been tested on a physical R36S.

Full 1.0 build for Linux ARM64. Download **NFSMW-R36S-Vulkan-1.0.zip** under Assets. The checker is included. GitHub source archives do not include the handheld runtime.

1. Extract into `ports`.
2. Check **both** required 2005 PC files with `NFSMW-Check.html` and copy them with the game folders into `ports/nfsmw-vk/gamedata/`. No game data, EXE or DLL is bundled.
3. Launch **NFSMW 1.0**. Start with Vulkan, 480 × 360 and draw distance 220. You can select OpenGL ES, remap buttons, the D-pad and both sticks, and enable or skip video playback.

[Files, checksums and controls](https://github.com/arslanov-studio/NFSMW-R36S-Vulkan#en)
