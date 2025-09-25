cat > clean_files.sh << 'EOF'
#!/bin/bash

if [ $# -ne 2 ]; then
    echo "Использование: $0 <путь_к_директории> <количество_дней>"
    exit 1
fi

directory="$1"
days="$2"

if [ ! -d "$directory" ]; then
    echo "Ошибка: Директория '$directory' не существует"
    exit 1
fi

if ! [[ "$days" =~ ^[0-9]+$ ]] || [ "$days" -le 0 ]; then
    echo "Ошибка: Количество дней должно быть положительным числом"
    exit 1
fi

echo "Поиск файлов в '$directory' старше $days дней..."
find "$directory" -type f -mtime +"$days" -exec rm -f {} +
echo "Готово!"
EOF