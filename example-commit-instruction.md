# Як писати повідомлення комітів

Рекомендований формат для Poligone. Він спирається на [останні 40 комітів Ekzeckt у `main`](https://github.com/Novarior/Ekzeckt/commits/main/): короткий англійський заголовок, а для більших змін — кілька змістовних пунктів.

## Шаблон

```text
type(scope): verb + result

- What changed and why
- What you verified, if relevant
```

1. **Один коміт — одна логічна зміна.** Перед написанням перевір підготовлені до коміту зміни (`git diff --cached` або **Staged Changes** у Visual Studio). Не включай у повідомлення те, чого немає в коміті.
2. **Заголовок англійською.** Починай з дієслова (`add`, `fix`, `move`, `remove`), називай конкретний результат і не став крапку в кінці. Орієнтир — до 72 символів. `scope` позначає частину проєкту: `vec3`, `vec4`, `mat3`, `mat4` або `vs`.
3. **Додавай опис, тільки якщо він щось пояснює.** Відділи його порожнім рядком. У 1–3 пунктах поясни, чому потрібна зміна, яку поведінку вона змінює і що фактично перевірено.

## Типи

| Тип | Коли вживати |
| --- | --- |
| `feat` | Нова можливість |
| `fix` | Виправлення бага |
| `refactor` | Перебудова коду без зміни поведінки |
| `build` | Зміни CMake, Visual Studio або налаштувань збірки |
| `test` | Додавання або зміна тестів |
| `docs` | Зміни документації |
| `ci` | Зміни автоматичної збірки, наприклад GitHub Actions |
| `chore` | Дрібне обслуговування, наприклад `.gitignore` |

## Приклади

- Замість `minor update` → `feat(vec4): add scalar multiplication`
- Замість `fix math` → `fix(mat3): use each vector component in multiplication`
- Замість `update project` → `build(vs): switch the project to C++20`

Приклад із тілом повідомлення на основі правок `vec3`:

```text
fix(vec3): support scalar multiplication on either side

- Implement scalar-times-vector as a free function that returns by value.
- Give length() an out-of-line definition for callers in other files.
- Verify vector operations with a standalone MSVC test.
```
