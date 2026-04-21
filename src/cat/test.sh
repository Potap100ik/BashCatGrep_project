#!/usr/bin/env bash
# --- run ---
# make valgrind
# make test
# LEAK SUMMARY - В ПОИСК log.txt
# -----------

set -u  # строгость к неинициализированным переменным
# --- Параметры ---
TARGET="${1:-cat_h}"       
BIN="${2:-./cat_h}"    
VG="${3:-}"

VG_F1=(--leak-check=full --show-leak-kinds=all --track-origins=yes --num-callers=30 --run-libc-freeres=yes)
VG_F21=(--tool=memcheck --leak-check=yes)

VG_F=""

if [[ "$VG" == "valgrind" ]]; then
    VG_F=("${VG_F21[@]}")
fi

LEAKS=${VG}
LEAKS_FLAGS="${VG_F}"

FILENAME="mytest"
# -----------------
# Цвета (через ANSI)
RED="\033[31m"
GREEN="\033[32m"
YELLOW="\033[33m"
BLUE="\033[34m"
BOLD="\033[1m"
RESET="\033[0m"

info() {   printf "%b[INFO]%b %s\n" "${BLUE}${BOLD}" "${RESET}" "$*"; }
ok()   {   printf "%b[OK]  %b %s\n" "${GREEN}${BOLD}" "${RESET}" "$*"; }
warn() {   printf "%b[WARN]%b %s\n" "${YELLOW}${BOLD}" "${RESET}" "$*"; }
err()  {   printf "%b[ERR] %b %s\n" "${RED}${BOLD}" "${RESET}" "$*"; }


# --- Сборка ---
info "Сборка цели '${TARGET}'…"
if make "${TARGET}"; then
  ok "Сборка прошла успешно."
else
  err "Сборка неудачна. Автотесты остановлены."
  exit 1
fi


TESTS_POSIX=(
  "-b"
  "-e"
  "-n"
  "-s"
  "-t"
  "-v"
)
TESTS_GNU=(
  "--number-nonblank"
  "--number"
  "--squeeze-blank"
  "--"
)

TESTS_MIX=(
  "${TEST_POSIX[@]}"
  "${TESTS_GNU[@]}"
  "-bent"
  "-benst"
  "-nTb"
  "-n --squeeze-blank"
  ""
  "-bnt ${FILENAME}"
)
TEST_ERR=(
  "-e-t ${FILENAME}"
  "${FILENAME}_doesnt_exists" #ERR
  "-n -t -b ---" #ERR
  "-test.txt" #ERR
  "--hello gnu --squeeze-blank"
)




# text in file switch


TESTS_FILE_N_INPUT=(
  "printf \"\n\nabc\nabc\" > ${FILENAME}"
  "printf \"\nabc\nabc\" > ${FILENAME}"
  "printf \"abc\nabc\n\nabc\n\n\привет\" > ${FILENAME}"
  "printf \"abc\nabc\n\nabc\n\n\привет\n\" > ${FILENAME}"
  "printf \"abc\nabc\n\nabc\n\n\привет\rкаретка\n\n\" > ${FILENAME}"
  "printf \"\n\n\nabc\n\tabc\t\n\nabc\n\n\привет\n\n\t\n\n\n\" > ${FILENAME}"
)


TESTS_FILE_T_INPUT=(
  "printf \"\t\nabc\tabc\n\t\t\n\t\" > ${FILENAME}"
)

CAT_LOG=log_cat.txt
cat_h_LOG=cat_h_log.txt
COLOR=$BOLD

# используется для выполнения программы с одним файлом, но разным текстом внутри него
i=1
for test_text in "${TESTS_FILE_N_INPUT[@]}"; do
    printf "${BLUE}${BOLD}Тест №%d: [%s]${RESET}\n" "$i" "${test_text}"
    printf 
    # выполнение команды
    eval "$test_text"    

# выполнение программы с массивом аргументов параллельно с другой программой
  j=1
  for test_cmd in "${TESTS_MIX[@]}"; do
      COLOR=$BLUE

      # printf "${BLUE}${BOLD}Тест №%d/%d: НАЧАЛО${RESET}\n" "$i" "$j"
      # printf "аргументы: [%s %s]" "${test_cmd}" "${FILENAME}"

      read -r -a args <<< "$test_cmd"

      # printf "${YELLOW}${BOLD}\n$BIN${RESET}\n"

      if [[ -n "$LEAKS" ]]; then
      "$LEAKS" "${LEAKS_FLAGS[@]}" "$BIN" "${args[@]}" "${FILENAME}" >> $cat_h_LOG
      else
      "$BIN" "${args[@]}" "${FILENAME}" >> $cat_h_LOG
      fi     
      # printf "${YELLOW}${BOLD}\ncat${RESET}\n"
      cat  "${args[@]}" "${FILENAME}" >> $CAT_LOG 2>>$CAT_LOG
      
      if cmp -s $CAT_LOG $cat_h_LOG
      then
      COLOR=$GREEN
      printf "${COLOR}${BOLD}Тест №%d/%d: КОНЕЦ${RESET}\t" "$i" "$j" 
      printf "аргументы: [%s %s]\n" "${test_cmd}" "${FILENAME}"
      else
      printf "${BLUE}${BOLD}Тест №%d/%d: НАЧАЛО${RESET}\t" "$i" "$j"
      printf "аргументы: [%s %s]\n" "${test_cmd}" "${FILENAME}"
      COLOR=$RED
      argument1_output=$(cat $cat_h_LOG)
      printf "%-15s:\n[%s]\n" "$cat_h_LOG" "$argument1_output"
      argument2_output=$(cat $CAT_LOG)
      printf "%-15s:\n[%s]\n${COLOR}" "$CAT_LOG" "$argument2_output"
      
      diff -e $CAT_LOG $cat_h_LOG
      printf "${BOLD}\nТест №%d/%d: КОНЕЦ${RESET}\n" "$i" "$j"
      fi

      # printf "${COLOR}${BOLD}\nТест №%d/%d: КОНЕЦ${RESET}\n" "$i" "$j"
      rm $cat_h_LOG $CAT_LOG
      ((j++))
  done


    # printf "${GREEN}${BOLD}Тест №%d: конец${RESET}\n\n" "$i"
    ((i++))
done
# rm $FILENAME