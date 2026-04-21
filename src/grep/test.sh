#!/usr/bin/env bash
# --- run ---
# make valgrind
# make test
# LEAK SUMMARY - В ПОИСК log.txt
# -----------

set -u  # строгость к неинициализированным переменным
# --- Параметры -------------------------

TARGET="${1:-grep_h}"       
BIN="${2:-./grep_h}"    
VG="${3:-}"
# DIR="${4:-}"

VG_F1=(--leak-check=full --show-leak-kinds=all --track-origins=yes --num-callers=30 --run-libc-freeres=yes)
VG_F21=(--tool=memcheck --leak-check=yes)

VG_F=""

if [[ "$VG" == "valgrind" ]]; then
    VG_F=("${VG_F21[@]}")
fi

LEAKS=${VG}
LEAKS_FLAGS="${VG_F}"

FILENAME="test"
FILENAME2="test2"
PATFILE="pattern"

# -----------------------------------------

# Цвета (через ANSI)
RED="\033[31m"
GREEN="\033[32m"
YELLOW="\033[33m"
BLUE="\033[34m"
BOLD="\033[1m"
RESET="\033[0m"


YELLOW_BACK="\033[43m"

info() {   printf "%b[INFO]%b %s\n" "${BLUE}${BOLD}" "${RESET}" "$*"; }
ok()   {   printf "%b[OK]  %b %s\n" "${GREEN}${BOLD}" "${RESET}" "$*"; }
warn() {   printf "%b[WARN]%b %s\n" "${YELLOW}${BOLD}" "${RESET}" "$*"; }
err()  {   printf "%b[ERR] %b %s\n" "${RED}${BOLD}" "${RESET}" "$*"; }

log_test() {
  local i="$1"; shift
  local msg="$1"; shift
  local color="${1:-$BLUE}"   # можно передать цвет, иначе BLUE
  printf "%bТест №%d: %s%b\n" "${color}${BOLD}" "$i" "$msg" "${RESET}"
}


# --- Сборка ---
info "Сборка цели '${TARGET}'…"
if make "${TARGET}"; then
  ok "Сборка прошла успешно."
else
  err "Сборка неудачна. Автотесты остановлены."
  exit 1
fi

#  --- TEСТЫ ----

TESTS_GREP_PARAM=(
  "-eiclohnsfv"
  "-ef ${PATFILE}.txt"
  "-e at ${FILENAME}.txt"
  "-i -i -i -i -i -l -f ${FILENAME}.txt ${FILENAME2}.txt"
)

TEST_GREP_PREVIEW=(
  "touch ${PATFILE}.txt"
  "printf \"aT\ntt\n\" > ${PATFILE}.txt"
  "printf \"The black cat s\nThe blaTck at s\nTat bl matter s\nThe black rat s\" > ${FILENAME}.txt"
  "printf \"123456\" > ${FILENAME2}.txt"
)


########################
# enum enum_err_grep_cat {
#     ERR_NO_ERROR = 0,
#     ERR_FILEOPEN,
#     ERR_FILE_MISS,
#     ERR_NO_ARG,
#     ERR_PAT_COMPILE,
#     ERR_MEM_ALLOC
# };
########################
TEST_GREP_ERR=(
  #  -s проверка ++
  #ERR_FILEOPEN
  "-e at file_doesnt_exists.ups ${FILENAME}.txt -e at" 
  "-f file_doesnt_exists.ups ${FILENAME}.txt -e at" 
  "at file_doesnt_exists.ups ${FILENAME}.txt -e at" 
  # ERR_FILE_MISS
  # "-e at -e hel -nl -i -i -i" 
  "-f ${PATFILE} -i -n -nih" 
  "-in"
  # ERR_PAT_COMPILE
  " -e at ${FILENAME}.txt -e \"[1-0]\"" 
  # ERR_NO_ARG
  "-hello_world ${FILENAME}"

    #-s flag
  "-s -e at file_doesnt_exists.ups ${FILENAME}.txt -e at" 
  "-s -f file_doesnt_exists.ups ${FILENAME}.txt -e at" 
  "-s at file_doesnt_exists.ups ${FILENAME}.txt -e at" 
  # "-s -e at -e hel -nl -i -i -i" 
  # "-s -f ${PATFILE} -i -n -nih" 
  "-s -in"
  "-s -e at ${FILENAME}.txt -e \"[1-0]\"" 
  "-s -hello_world ${FILENAME}"
  "-i -i -i -i -i -l -f -e ${FILENAME}.txt -e ${FILENAME2}.txt"
)

TESTS_GREP_PARAM2=(
  "${TESTS_GREP_PARAM[@]}"
  # "-e aT -e tt"
  # "-e aT -e tt -c"
  # "-e aT -e tt -l"
  # "-e aT -e tt -i"
  # "-e aT -e tt -o"
  # "-e aT -e tt -h"
  # "-e aT -e tt -n"

  # "-e aT -e tt -n"
  # "-e aT -e tt -nc"
  # "-e aT -e tt -nl"
  # "-e aT -e tt -ni"
  # "-e aT -e tt -no"
  # "-e aT -e tt -nh"
  # "-e aT -e tt -n"

  # "-e aT -e tt -cv"
  # "-e aT -e tt -lv"
  # "-e aT -e tt -iv"
  # "-e aT -e tt -ov"
  # "-e aT -e tt -hv"
  # "-e aT -e tt -nv"

  
  # "-f ${PATFILE}.txt"
  # "-f ${PATFILE}.txt -c"
  # "-f ${PATFILE}.txt -l"
  # "-f ${PATFILE}.txt -i"
  # "-f ${PATFILE}.txt -o"
  # "-f ${PATFILE}.txt -h"
  # "-f ${PATFILE}.txt -n"

  # "-f ${PATFILE}.txt -cv"
  # "-f ${PATFILE}.txt -lv"
  # "-f ${PATFILE}.txt -iv"
  # "-f ${PATFILE}.txt -ov"
  # "-f ${PATFILE}.txt -hv"
  # "-f ${PATFILE}.txt -nv"
  # "-f ${PATFILE}.txt -i"
  # "-f ${PATFILE}.txt -o"
  # "-f ${PATFILE}.txt -h"
  # "-f ${PATFILE}.txt -n"

  # "-f ${PATFILE}.txt -cv"
  # "-f ${PATFILE}.txt -lv"
  # "-f ${PATFILE}.txt -iv"
  # "-f ${PATFILE}.txt -ov"
  # "-f ${PATFILE}.txt -hv"
  # "-f ${PATFILE}.txt -nv"
  "${TEST_GREP_ERR[@]}"
)
# ---------------------------------------------------------


# FILENAMES=(${FILENAME}.txt ${FILENAME2}.txt)
GREP_LOG=log_cat.txt
grep_h_LOG=cat_h_log.txt
COLOR=$BOLD


for test_cmd in "${TEST_GREP_PREVIEW[@]}"; do
    eval "$test_cmd"
done

i=1
for test_cmd in "${TESTS_GREP_PARAM2[@]}"; do
      COLOR=$BLUE
    # printf "аргументы: [%s %s %s]\n" "${test_cmd}" "${FILENAME}.txt" "${FILENAME2}.txt"
      
    read -r -a args <<< "$test_cmd"
    # printf "${YELLOW}${BOLD}%s${RESET}\n" "${BIN}"

    if [[ -n "$LEAKS" ]]; then
    "$LEAKS" "${LEAKS_FLAGS[@]}" "$BIN" "${args[@]}" "${FILENAME}.txt" "${FILENAME2}.txt" >> $grep_h_LOG
    else
    "$BIN" "${args[@]}" "${FILENAME}.txt" "${FILENAME2}.txt" >> $grep_h_LOG
    fi
    # printf "${YELLOW}${BOLD}grep${RESET}\n" "$i"
    # grep --color=always "${args[@]}" "${FILENAME}.txt" "${FILENAME2}.txt"  >> $GREP_LOG 2>>$GREP_LOG
    grep "${args[@]}" "${FILENAME}.txt" "${FILENAME2}.txt"  >> $GREP_LOG 2>>$GREP_LOG
 if cmp -s $GREP_LOG $grep_h_LOG
      then
      COLOR=$GREEN
      printf "${COLOR}${BOLD}Тест №%d: КОНЕЦ${RESET}\t" "$i"
      printf "аргументы: [%s %s %s]\n" "${test_cmd}" "${FILENAME}" "${FILENAME2}.txt"
      else
      printf "${BLUE}${BOLD}Тест №%d: НАЧАЛО${RESET}\t" "$i"
      printf "аргументы: [%s %s %s]\n" "${test_cmd}" "${FILENAME}" "${FILENAME2}.txt"
      COLOR=$RED
      argument1_output=$(cat $grep_h_LOG)
      printf "${YELLOW}%-15s:${RESET}\n[%s]\n" "$grep_h_LOG" "$argument1_output"
      argument2_output=$(cat $GREP_LOG)
      printf "${YELLOW}%-15s:${RESET}\n[%s]\n${RED}" "$GREP_LOG" "$argument2_output"
      # printf "${RED}diff:\n"
      # diff -e $GREP_LOG $grep_h_LOG
      printf "${BOLD}\nТест №%d: КОНЕЦ${RESET}\n" "$i"
      fi
      rm $grep_h_LOG $GREP_LOG

    ((i++))
done

