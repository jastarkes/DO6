#!/bin/bash

S21_CAT="../s21_cat"

if [ ! -f "$S21_CAT" ]; then
    echo "$S21_CAT not found."
    exit 1
fi

create_test_files() {
    cat > "test_empty_lines.txt" << EOF
line 1

line 3



line 7
EOF

    # с непечатаемыми символами
    echo -e "Hello\tWorld\nTab\tCharacter\nControl\001Character" > "test_nonprintable.txt"
    
    # с длинными строками
    python3 -c "print('A' * 1000)" > "test_long_line.txt"
    
    # Пустой файл
    touch "test_empty.txt"
}

run_test() {
    local flags="$1"
    local file="$2"
    
    echo ""
    echo "$test_name"
    echo "$flags $file"
    
    cat $flags $file > original_output.txt 2> original_error.txt
    local original_exit_code=$?
    
    $S21_CAT $flags $file > s21_output.txt 2> s21_error.txt
    local s21_exit_code=$?
    
    if [ $original_exit_code -ne $s21_exit_code ]; then
        echo "False! cat: $original_exit_code, s21_cat: $s21_exit_code"
    fi
    
    if diff -q original_output.txt s21_output.txt > /dev/null; then
        echo "True"
    else
        echo "False:"
        diff -u original_output.txt s21_output.txt
    fi
    
    if diff -q original_error.txt s21_error.txt > /dev/null; then
        echo "True"
    else
        echo "False:"
        diff -u original_error.txt s21_error.txt
    fi
    
    rm -f original_output.txt original_error.txt s21_output.txt s21_error.txt
}

create_test_files

run_test "nonflags" "" "testfile.txt"
run_test "-b" "testfile.txt"
run_test "-n" "testfile.txt"
run_test "-s" "test_empty_lines.txt"
run_test "-E" "testfile.txt"
run_test "-T" "test_nonprintable.txt"
run_test "-e" "testfile.txt"
run_test "-t" "test_nonprintable.txt"
run_test "-v" "test_nonprintable.txt"
run_test "-be" "testfile.txt"
run_test "-ns" "test_empty_lines.txt"
run_test "-nt" "test_nonprintable.txt"
run_test "" "nonexistent_file.txt"
run_test "" "test_empty.txt"
run_test "" "test_long_line.txt"
run_test "" "testfile.txt test_empty_lines.txt"
run_test "--number" "testfile.txt"
run_test "--number-nonblank" "testfile.txt"
run_test "--squeeze-blank" "test_empty_lines.txt"
run_test "-be" "testfile.txt"

rm -f test_empty_lines.txt test_nonprintable.txt test_long_line.txt test_empty.txt

echo ""
echo "Done!"