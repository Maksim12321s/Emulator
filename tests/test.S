# test.S — проверка эхо-устройства lnh64
# Повторяет обращения lnh_ins_sync(1, 0x1234, 42) из sw-kernel-lib

    .section .text
    .globl _start
_start:
    li   t0, 0x60000000      # база SPE — ДОЛЖНА совпадать с базой устройства в плагине

    li   t1, 0x1234
    sd   t1, 0x00(t0)        # запись KEY2LNH  (смещение 0x00) — ключ
    li   t1, 0x2A
    sd   t1, 0x10(t0)        # запись VAL2LNH  (смещение 0x10) — значение 42
    li   t1, (0x2 << 9) | 1  # INS (код 0x2) << 9, структура 1 → 0x401
    sd   t1, 0x20(t0)        # запись CMD2LNH  (смещение 0x20) — запуск команды
    ld   t2, 0x18(t0)        # чтение LNH_STATE (смещение 0x18) — статус
    ld   t3, 0x00(t0)        # чтение LNH2KEY  (смещение 0x00) — ключ результата

    # Завершение: пишем 1 в tohost → Spike выходит с кодом 0
    li   t1, 1
    la   t4, tohost
    sd   t1, 0(t4)
1:  j    1b                  # ждём, пока Spike заметит tohost

# Специальные переменные, через которые программа «разговаривает» со Spike
    .section .tohost, "aw", @progbits
    .align 6
    .globl tohost
tohost:   .dword 0
    .align 6
    .globl fromhost
fromhost: .dword 0