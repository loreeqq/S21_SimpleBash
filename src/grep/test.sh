#!/bin/bash

S21_GREP="./s21_grep"
GNU_GREP="grep"

TMP1=$(mktemp)
TMP2=$(mktemp)

trap 'rm -f "$TMP1" "$TMP2"' EXIT

fail() {
    echo "FAIL: $1"
    exit 1
}

pass() {
    echo "PASS: $1"
}

test_i() {
    $S21_GREP -i src test/1.txt > "$TMP1"
    $GNU_GREP -i src test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-i mismatch on test/1.txt"
    pass "-i"
}

test_v() {
    $S21_GREP -v src test/1.txt > "$TMP1"
    $GNU_GREP -v src test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-v mismatch on test/1.txt"
    pass "-v"
}

test_c() {
    $S21_GREP -c hhru test/3.txt > "$TMP1"
    $GNU_GREP -c hhru test/3.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-c mismatch on test/3.txt"
    pass "-c"
}

test_e() {
    $S21_GREP -evls test/1.txt > "$TMP1"
    $GNU_GREP -evls test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-e mismatch on test/1.txt"
    pass "-e"
}

test_multiple_e() {
    $S21_GREP -e src -e test -e hello test/1.txt > "$TMP1"
    $GNU_GREP -e src -e test -e hello test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "Multiple -e flags mismatch"
    pass "Multiple -e flags"
}

test_l() {
    $S21_GREP -l src test/* > "$TMP1"
    $GNU_GREP -l src test/* > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-l mismatch on test/*.txt"
    pass "-l"
}

test_n() {
    $S21_GREP -n src test/1.txt > "$TMP1"
    $GNU_GREP -n src test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-n mismatch"
    pass "-n"
}

test_h_single_file() {
    $S21_GREP -h src test/1.txt > "$TMP1"
    $GNU_GREP -h src test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-h flag mismatch on single file"
    pass "-h flag (single file)"
}

test_h_with_other_flags() {
    $S21_GREP -h -n src test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP -h -n src test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-h -n combination mismatch"
    pass "-h -n combination"
}


test_s() {
    $S21_GREP -s src nofile test/1.txt nofile > "$TMP1"
    $GNU_GREP -s src nofile test/1.txt nofile > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-s mismatch"
    pass "-s"
}

test_combination() {
    $S21_GREP -i -n -v src test/1.txt > "$TMP1"
    $GNU_GREP -i -n -v src test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "Flag combination -i -n -v mismatch"
    pass "Flag combination -i -n -v"
}

test_c_l_combination() {
    $S21_GREP -c -l src test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP -c -l src test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-c -l combination mismatch"
    pass "-c -l combination"
}

test_multiple_files() {
    $S21_GREP src test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP src test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "Multiple files without flags mismatch"
    pass "Multiple files"
}

test_pattern_special_chars() {
    $S21_GREP "test.*src" test/1.txt > "$TMP1"
    $GNU_GREP "test.*src" test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "Pattern with special chars mismatch"
    pass "Pattern with special chars"
}

test_i_multiple_files() {
    $S21_GREP -i SRC test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP -i SRC test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-i with multiple files mismatch"
    pass "-i with multiple files"
}

test_v_c_combination() {
    $S21_GREP -v -c src test/1.txt > "$TMP1"
    $GNU_GREP -v -c src test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-v -c combination mismatch"
    pass "-v -c combination"
}

test_e_in_middle() {
    $S21_GREP -i -e src -n test/1.txt > "$TMP1"
    $GNU_GREP -i -e src -n test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-e in middle of flags mismatch"
    pass "-e in middle of flags"
}

test_combined_flags() {
    $S21_GREP -inv src test/1.txt > "$TMP1"
    $GNU_GREP -inv src test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "Combined flags -inv mismatch"
    pass "Combined flags -inv"
}

test_empty_pattern() {
    $S21_GREP -e "" test/1.txt > "$TMP1"
    $GNU_GREP -e "" test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "Empty pattern mismatch"
    pass "Empty pattern"
}

test_l_v_combination() {
    $S21_GREP -l -v src test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP -l -v src test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-l -v combination mismatch"
    pass "-l -v combination"
}

test_multiple_patterns_v() {
    $S21_GREP -v -e src -e test test/1.txt > "$TMP1"
    $GNU_GREP -v -e src -e test test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "Multiple patterns with -v mismatch"
    pass "Multiple patterns with -v"
}

test_f() {
    $S21_GREP -f test/patterns.txt test/1.txt test/2.txt test/3.txt test/4.txt > "$TMP1"
    $GNU_GREP -f test/patterns.txt test/1.txt test/2.txt test/3.txt test/4.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-f mismatch"
    pass "-f"
}

test_o() {
    $S21_GREP -o -f test/patterns.txt test/1.txt test/2.txt test/3.txt test/4.txt > "$TMP1"
    $GNU_GREP -o -f test/patterns.txt test/1.txt test/2.txt test/3.txt test/4.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-o mismatch"
    pass "-o"
}

test_o_n() {
    $S21_GREP -o -n "src" test/1.txt > "$TMP1"
    $GNU_GREP -o -n "src" test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-o -n mismatch"
    pass "-o -n"
}

test_o_h() {
    $S21_GREP -o -h "src" test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP -o -h "src" test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-o -h mismatch"
    pass "-o -h"
}

test_o_multiple_files() {
    $S21_GREP -o "test" test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP -o "test" test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-o with multiple files mismatch"
    pass "-o with multiple files"
}

test_o_i() {
    $S21_GREP -o -i "SRC" test/1.txt > "$TMP1"
    $GNU_GREP -o -i "SRC" test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-o -i mismatch"
    pass "-o -i"
}

test_o_v() {
    $S21_GREP -o -v "nonexistent" test/1.txt > "$TMP1"
    $GNU_GREP -o -v "nonexistent" test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-o -v mismatch"
    pass "-o -v"
}

test_c_o_combination() {
    $S21_GREP -c -o "src" test/1.txt > "$TMP1"
    $GNU_GREP -c -o "src" test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-c -o combination mismatch"
    pass "-c -o (should suppress -o output)"
}

test_l_o_combination() {
    $S21_GREP -l -o "src" test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP -l -o "src" test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-l -o combination mismatch"
    pass "-l -o (should behave like -l only)"
}

test_n_l_combination() {
    $S21_GREP -n -l "src" test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP -n -l "src" test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-n -l combination mismatch"
    pass "-n -l (should behave like -l only)"
}

test_s_o() {
    $S21_GREP -s -o "src" nofile test/1.txt > "$TMP1"
    $GNU_GREP -s -o "src" nofile test/1.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-s -o mismatch"
    pass "-s -o"
}

test_f_o_n_h() {
    $S21_GREP -f test/patterns.txt -o -n -h test/1.txt test/2.txt > "$TMP1"
    $GNU_GREP -f test/patterns.txt -o -n -h test/1.txt test/2.txt > "$TMP2"
    cmp -s "$TMP1" "$TMP2" || fail "-f -o -n -h mismatch"
    pass "-f -o -n -h"
}

test_i
test_v
test_c
test_e
test_multiple_e
test_l
test_n
test_h_single_file
test_h_with_other_flags
test_s
test_combination

test_c_l_combination
test_multiple_files
test_pattern_special_chars
test_i_multiple_files
test_v_c_combination
test_e_in_middle
test_combined_flags
test_empty_pattern
test_l_v_combination
test_multiple_patterns_v

test_f
test_o

test_o_n
test_o_h
test_o_multiple_files
test_o_i
test_o_v
test_c_o_combination
test_l_o_combination
test_n_l_combination
test_s_o
test_f_o_n_h