# Thread-Safe Buffer Manager

Кроссплатформенная программа для управления потокобезопасным буфером с поддержкой многопоточности.

## Требования

- GCC/Clang (Linux/macOS) или MinGW (Windows) с поддержкой C++17
- Make 

## Сборка

### Способ 1: Использование Makefile (рекомендуется)

```bash
# Сборка программы
make

# Сборка и запуск
make run

# Очистка build артефактов
make clean

# Сборка с debug символами
make debug

# Сборка с оптимизацией
make release