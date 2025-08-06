# Показать справку
help:
	@echo "$(GREEN)Доступные команды:$(NC)"
	@$(show_help)

# Сборка (all)
build: _build
all: build

# Сборка документации (dvi)
doc: _clean _docs_report
dvi: doc

# Создание дистрибутива
dist: _clean _dist_prepare _dist_archive

# Установка приложения
install: _clean _build _install

# Удаление приложения
uninstall: _uninstall

# Запуск тестов
test: _clean test-style _start_test

# Запуск тестов с покрытием кода
test-coverage: _clean test-style _start_test _start_test_coverage

# Запуск тестов с проверкой утечек памяти
test-valgrind: _clean test-style _start_test _start_test_coverage _start_valgrind_tail

# Проверка и форматирование кода
test-style: _style_cpp _style_sh _style_ui _style_qss

# Генерация моделей
test-models_gen:
	@chmod +x tests/scripts/generate_sphere.py
	@cd tests/scripts && python3 ./generate_sphere.py

# Запуск контейнера ubuntu_dev
docker-ubuntu_dev:
	@cd ../Docker/ubuntu_dev && make

# Вход в контейнер ubuntu_dev
docker-ubuntu_dev-enter:
	@cd ../Docker/ubuntu_dev && make enter

# Выключение контейнера ubuntu_dev
docker-ubuntu_dev-off:
	@cd ../Docker/ubuntu_dev && make off

# Сборка образа и запуск контейнера GitLab CI
docker-ubuntu_ci:
	@cd ../Docker/ubuntu_ci && make

# Очистка
clean: _clean

include makefiles/variables.mk
include makefiles/utils.mk
include makefiles/style.mk
include makefiles/doxygen.mk
include makefiles/clean.mk
include makefiles/build.mk
include makefiles/test.mk
include makefiles/valgrind.mk
include makefiles/install.mk
include makefiles/dist.mk

PHONY: help docker-ubuntu_dev docker-ubuntu_dev-off docker-ubuntu_ci test-style doc dvi clean models-gen
