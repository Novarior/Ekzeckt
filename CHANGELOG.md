# Історія змін Ekzeckt

Вибрані етапи з 256 комітів локальної гілки `main`, від 2023-02-25 до 2026-12-17. Заголовки описують етапи роботи, а не офіційні релізи. Опублікована історія: [GitHub](https://github.com/Novarior/Ekzeckt/commits/main/). Незавершені задачі: [поточний стан проєкту](current-progress.md).

## 2026-12-17: конфігурація Windows і матриці

- `PathTool` знаходить ресурси поруч із `.exe`. У Windows один `window.json` у `Saved Games/Ekzeckt` зберігає налаштування вікна й гучності в окремих секціях. На першому запуску створюються стандартні налаштування, а пошкоджений файл не перезаписується.
- Додано матриці 3×3 і 4×4, вектори та `mathUtils`; математичні файли підключено до збірки Visual Studio.
- Пройшли чиста збірка Debug x64, 12 перевірок `PathTool` і три цикли читання й запису конфіга на тимчасових файлах. Запуск гри й збірку macOS не перевіряли. Коміт: `462374d`.

## 2026-12-12: перегляд зоряних систем у редакторі

- `SolarMapView` перенесено в `GalaxyModel`, додано заготовку `SpaceWorld` і розрахунки параметрів зір у `StarMath`. У редакторі можна переглядати дані зорі; оновлено сонячні шейдери та їхню підготовку.
- Файли Visual Studio перейменовано з `Project1` на `Ekzeckt`, а до solution підключено сусідній `Poligone`. [`627c437`](https://github.com/Novarior/Ekzeckt/commit/627c437).

## 2026-08: галактика, шейдери та C++20

- Додано спіральну модель галактики в редакторі, панорамування, зум і діагностику. Згодом зум переведено на логарифмічну шкалу та уточнено генерацію рукавів. [`c4371b8`](https://github.com/Novarior/Ekzeckt/commit/c4371b8), [`d24f9c9`](https://github.com/Novarior/Ekzeckt/commit/d24f9c9), [`c639dae`](https://github.com/Novarior/Ekzeckt/commit/c639dae).
- Додано `ShaderManager` і оновлення шейдерів через стани; зʼявився перегляд даних найближчої зорі. [`5cc2c7c`](https://github.com/Novarior/Ekzeckt/commit/5cc2c7c), [`465944b`](https://github.com/Novarior/Ekzeckt/commit/465944b).
- Проєкт перейшов на C++20; додано `DashedCircleShape` та першу версію `SolarMapView`. Після цього змінювали `CMakeLists.txt` і `.gitignore`; фінальний merge не змінив дерево відносно першого батьківського коміту. [`cbc785b`](https://github.com/Novarior/Ekzeckt/commit/cbc785b), [`50cc603`](https://github.com/Novarior/Ekzeckt/commit/50cc603), [`7208739`](https://github.com/Novarior/Ekzeckt/commit/7208739), [`1484809`](https://github.com/Novarior/Ekzeckt/commit/1484809).

## 2026-06–07: інвентар, редактор і спільний GUI

- У липні в `main` злили [PR #13](https://github.com/Novarior/Ekzeckt/pull/13): переробили `Inventory` та `InventoryGUI`, змінили предмети й повернули `Process` до набору станів. Експериментальний `Polygone` у червні додали й потім прибрали з дерева Ekzeckt. [`33f670e`](https://github.com/Novarior/Ekzeckt/commit/33f670e), [`8d270a3`](https://github.com/Novarior/Ekzeckt/commit/8d270a3), [`30571b1`](https://github.com/Novarior/Ekzeckt/commit/30571b1).
- Виправлено застосування роздільної здатності та генерацію квадратної карти висот; розширено `NoiceViewer` і перероблено багатопотоковий виклик моделей шуму. [`e4205de`](https://github.com/Novarior/Ekzeckt/commit/e4205de).
- `GuiComponent` став базою для GUI; оновлено кнопки, селектори та слайдери, додано `CheckBox`, спільний контейнер `IGUILayout` і `FontManager`. [`0faf858`](https://github.com/Novarior/Ekzeckt/commit/0faf858).

## 2026-05: перенесення на Windows

- Розпочато міграцію на Win32; коміт від 25 травня фіксує перший успішний запуск після перенесення. Далі виправили падіння під час завантаження GUI-стилю та зміну розміру вікна, повернули `SettingsState`. [`300314b`](https://github.com/Novarior/Ekzeckt/commit/300314b), [`5c1ea50`](https://github.com/Novarior/Ekzeckt/commit/5c1ea50), [`d281e10`](https://github.com/Novarior/Ekzeckt/commit/d281e10), [`8e8fd48`](https://github.com/Novarior/Ekzeckt/commit/8e8fd48), [`ba691b2`](https://github.com/Novarior/Ekzeckt/commit/ba691b2), [`0b0704f`](https://github.com/Novarior/Ekzeckt/commit/0b0704f).

## 2025: SFML 3, збірка macOS та предмети

- У січні завершено переписування під SFML 3.0; оновлено текстури й генератори, окремо виправлено L-систему. [`fcf8304`](https://github.com/Novarior/Ekzeckt/commit/fcf8304), [`813c7cd`](https://github.com/Novarior/Ekzeckt/commit/813c7cd), [`7693ed0`](https://github.com/Novarior/Ekzeckt/commit/7693ed0).
- У квітні додано GitHub Actions для збірки macOS, проведено пробні запуски workflow та виправлено створення, збереження й завантаження конфігурації вікна. [PR #11](https://github.com/Novarior/Ekzeckt/pull/11), [`b380e60`](https://github.com/Novarior/Ekzeckt/commit/b380e60).
- У [PR #12](https://github.com/Novarior/Ekzeckt/pull/12) розширено набір предметів і додано представлення предмета на мапі; перероблено інвентар, реєстр, ідентифікатори текстур та стилі GUI. [`b25bcbd`](https://github.com/Novarior/Ekzeckt/commit/b25bcbd).

## 2024: гучність, збірка й локалізація

- Додано керування гучністю зі збереженням і завантаженням значень, а також workflow для багатоплатформної збірки. У березні зафіксовано першу спробу додати локалізацію. [`f3493b1`](https://github.com/Novarior/Ekzeckt/commit/f3493b1), [`53eb6e6`](https://github.com/Novarior/Ekzeckt/commit/53eb6e6), [`640f024`](https://github.com/Novarior/Ekzeckt/commit/640f024).

## 2023: від прототипу до редактора

- **Лютий–липень.** Перший коміт, завантаження мапи й текстур, рух та зіткнення, ранні експерименти з деревами, прототип інвентарю й підрахунок монет. Почалася робота зі збереженням стану та CMake; зʼявилася підтримка SFML 2.6. [`a426d6b`](https://github.com/Novarior/Ekzeckt/commit/a426d6b), [`9e45e11`](https://github.com/Novarior/Ekzeckt/commit/9e45e11), [`d4fdf70`](https://github.com/Novarior/Ekzeckt/commit/d4fdf70), [`049e0b5`](https://github.com/Novarior/Ekzeckt/commit/049e0b5), [`044dcf5`](https://github.com/Novarior/Ekzeckt/commit/044dcf5), [`6144ea4`](https://github.com/Novarior/Ekzeckt/commit/6144ea4), [`c204578`](https://github.com/Novarior/Ekzeckt/commit/c204578).
- **Серпень–вересень.** Розвивали мапу, меню та стани; додали Simplex noise, L-системи з деревами на мапі, мінімапу, JSON через nlohmann і першу поведінку атаки ворога. [`1913eed`](https://github.com/Novarior/Ekzeckt/commit/1913eed), [`bbd07d4`](https://github.com/Novarior/Ekzeckt/commit/bbd07d4), [`368ac2b`](https://github.com/Novarior/Ekzeckt/commit/368ac2b), [`02fb8c9`](https://github.com/Novarior/Ekzeckt/commit/02fb8c9), [`f959a98`](https://github.com/Novarior/Ekzeckt/commit/f959a98).
- **Грудень.** Злили роботу над файловою системою, генераторами шуму та експериментальними вузлами редактора. [PR #1](https://github.com/Novarior/Ekzeckt/pull/1), [PR #2](https://github.com/Novarior/Ekzeckt/pull/2), [PR #3](https://github.com/Novarior/Ekzeckt/pull/3).
