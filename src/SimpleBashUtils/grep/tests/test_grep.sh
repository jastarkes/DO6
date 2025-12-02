#!/bin/bash

S21_GREP="../s21_grep"

if [ ! -f "$S21_GREP" ]; then
    echo "$S21_GREP not found."
    exit 1
fi

create_test_files() {
    cat > "test_main.txt" << EOF
Hello World
hello world
HELLO WORLD
This is a test file
for grep testing
It contains multiple lines
with different patterns
123 456 789
test@example.com
EOF

    cat > "test_patterns.txt" << EOF
hello
world
test
EOF

    cat > "test_empty_lines.txt" << EOF
line 1

line 3


line 6
EOF

    touch "test_empty.txt"
}

run_test() {
    local flags="$1"
    local pattern="$2"
    local file="$3"
    
    echo ""
    echo "grep $flags '$pattern' $file"
    
    grep $flags "$pattern" $file > original_output.txt 2> original_error.txt
    local original_exit_code=$?
    
    $S21_GREP $flags "$pattern" $file > s21_output.txt 2> s21_error.txt
    local s21_exit_code=$?
    
    if [ $original_exit_code -ne $s21_exit_code ]; then
        echo "Error! grep: $original_exit_code, s21_grep: $s21_exit_code"
    fi
    
    if diff -q original_output.txt s21_output.txt > /dev/null; then
        echo "True"
    else
        echo "False"
        diff -u original_output.txt s21_output.txt
    fi
    
    if diff -q original_error.txt s21_error.txt > /dev/null; then
        echo "True"
    else
        echo "False"
        diff -u original_error.txt s21_error.txt
    fi
    
    rm -f original_output.txt original_error.txt s21_output.txt s21_error.txt
}

create_test_files

# без флагов
run_test "" "Hello" "test_main.txt"
run_test "" "hello" "test_main.txt"
run_test "" "world" "test_main.txt"
run_test "" "[0-9]" "test_main.txt"

# -e (шаблон)
run_test "-e" "Hello" "test_main.txt"
run_test "-e" "hello" "test_main.txt"

# -i (игнорирование регистра)
run_test "-i" "hello" "test_main.txt"
run_test "-i" "HELLO" "test_main.txt"
run_test "-i" "world" "test_main.txt"

# -v (инвертировать совпадение)
run_test "-v" "hello" "test_main.txt"
run_test "-v" "test" "test_main.txt"
run_test "-v" "[0-9]" "test_main.txt"

# -c (подсчет совпадений)
run_test "-c" "hello" "test_main.txt"
run_test "-c" "world" "test_main.txt"

# -l (вывод только имен файлов)
run_test "-l" "hello" "test_main.txt test_empty_lines.txt"

# -n (вывод номеров строк)
run_test "-n" "hello" "test_main.txt"
run_test "-n" "world" "test_main.txt"

# -h (подавление имен файлов)
run_test "-h" "hello" "test_main.txt test_empty_lines.txt"
run_test "-h" "строка" "test_main.txt test_empty_lines.txt"

# -s (подавление сообщений об ошибках)
run_test "-s" "hello" "test_main.txt"

# -f (получение шаблонов из файла)
run_test "-f" "test_patterns.txt" "test_main.txt"

# -o (показать только совпадающую часть)
run_test "-o" "hello" "test_main.txt"
run_test "-o" "world" "test_main.txt"

run_test "-iv" "hello" "test_main.txt"
run_test "-in" "hello" "test_main.txt"
run_test "-ic" "hello" "test_main.txt"
run_test "-il" "hello" "test_main.txt test_empty_lines.txt"
run_test "-io" "hello" "test_main.txt"
run_test "-cn" "hello" "test_main.txt"
run_test "-cv" "hello" "test_main.txt"
run_test "-lv" "hello" "test_main.txt test_empty_lines.txt"
run_test "-nf" "test_patterns.txt" "test_main.txt"
run_test "-ef" "test_patterns.txt" "test_main.txt"
run_test "-if" "test_patterns.txt" "test_main.txt"
run_test "-vf" "test_patterns.txt" "test_main.txt"
run_test "-cf" "test_patterns.txt" "test_main.txt"
run_test "-lf" "test_patterns.txt" "test_main.txt test_empty_lines.txt"
run_test "-nf" "test_patterns.txt" "test_main.txt"
run_test "-hf" "test_patterns.txt" "test_main.txt test_empty_lines.txt"
run_test "-of" "test_patterns.txt" "test_main.txt"
run_test "-ho" "hello" "test_main.txt"

rm -f test_main.txt test_patterns.txt test_empty_lines.txt test_empty.txt

echo ""
echo "Done!"