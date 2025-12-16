#!/usr/bin/env bash

OK=0
FAIL=0

S21=./s21_cat
SYS=cat

FILES=("main.c" "Makefile" "flags_functions.c")

# наборы опций cat
OPTS=("" "-b" "-e" "-n" "-s" "-t" "-v" \
      "-bn" "-bs" "-bv" "-en" "-es" "-ev" "-ns" "-nv" "-sv" \
      "-ben" "-bes" "-bet" "-bvn" "-est" "-stv")

declare -a OK_TESTS=()
declare -a FAIL_TESTS=()

run_test() {
  local opts="$1"
  shift
  local files=("$@")

  local name="cat $opts ${files[*]}"

  $S21 $opts "${files[@]}" > s21_out 2> s21_err
  $SYS $opts "${files[@]}" > sys_out 2> sys_err

  if diff -q s21_out sys_out >/dev/null && diff -q s21_err sys_err >/dev/null; then
    OK_TESTS+=("$name")
    ((OK++))
  else
    FAIL_TESTS+=("$name")
    ((FAIL++))
  fi
}

# одиночные файлы
for f in "${FILES[@]}"; do
  for o in "${OPTS[@]}"; do
    run_test "$o" "$f"
  done
done

# несколько файлов
for o in "${OPTS[@]}"; do
  run_test "$o" "${FILES[@]}"
done

rm -f s21_out sys_out s21_err sys_err

# сначала все OK
echo "PASS TESTS:"
for test in "${OK_TESTS[@]}"; do
  echo "[PASS]   $test"
done

# потом все FAIL
if [ ${#FAIL_TESTS[@]} -gt 0 ]; then
  echo ""
  echo "FAIL TESTS:"
  for test in "${FAIL_TESTS[@]}"; do
    echo "[FAIL] $test"
  done
fi

echo ""
echo "OK:   $OK"
echo "FAIL: $FAIL"
