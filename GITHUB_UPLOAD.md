# Как опубликовать исходники на GitHub

## Через сайт GitHub

1. Откройте нужный репозиторий GitHub.
2. Если репозиторий уже существует, откройте его главную страницу и нажмите **Add file → Upload files**.
3. Распакуйте ZIP и перейдите **внутрь** папки `OrbitalStation`.
4. Перетащите содержимое этой папки (включая `src`, `shaders`, `assets`, `CMakeLists.txt`, `main.cpp` и `README.md`) на страницу загрузки.
5. Введите сообщение коммита, например `Add OrbitalStation Qt/OpenGL coursework`.
6. Нажмите **Commit changes** (или **Propose changes**, если интерфейс предлагает создание ветки).

**Важно:** GitHub в веб-интерфейсе не распаковывает загружаемый ZIP как проект. Не загружайте один ZIP-файл вместо исходников. Скрытые `.gitignore` и `.gitattributes` удобнее добавлять через Git или создать через **Add file → Create new file**.

## Через Git (рекомендуется для всех файлов, включая скрытые)

В терминале, находясь в папке `OrbitalStation`:

```bash
git init
git add .
git commit -m "Initial commit: orbital station coursework"
git branch -M main
git remote add origin https://github.com/USERNAME/REPOSITORY.git
git push -u origin main
```

Замените `USERNAME` и `REPOSITORY` своими значениями. Если репозиторий на GitHub **уже содержит коммиты** (например, README), сначала клонируйте его, скопируйте в него файлы проекта и выполните `git add`, `git commit` и `git push`. Не используйте принудительное `push --force` для существующего репозитория.

## Ссылка для курсового отчёта

После загрузки скопируйте URL репозитория из адресной строки браузера и укажите его в приложении А пояснительной записки.
