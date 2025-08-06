VERSION=2.0
APP_NAME=3DViewer
APP_DIR=$(HOME)/.local/share/applications
DESKTOP_FILE=$(APP_DIR)/$(APP_NAME).desktop
ICON_FILE=$(HOME)/.local/share/icons/hicolor/48x48/apps/$(APP_NAME).png

GREEN=\033[0;32m
NC=\033[0m

_install:
	@mkdir -p $(HOME)/.local/bin
	@install -m 755 ../build/$(APP_NAME) $(HOME)/.local/bin/
	@mkdir -p $(HOME)/.local/share/icons/hicolor/48x48/apps
	@install -m 644 ../src/resources/icon.png $(ICON_FILE)
	@mkdir -p $(APP_DIR)
	@echo "[Desktop Entry]" > $(DESKTOP_FILE)
	@echo "Version=$(VERSION)" >> $(DESKTOP_FILE)
	@echo "Type=Application" >> $(DESKTOP_FILE)
	@echo "Name=$(APP_NAME)" >> $(DESKTOP_FILE)
	@echo "Comment=Scientific calculator" >> $(DESKTOP_FILE)
	@echo "Exec=$(HOME)/.local/bin/$(APP_NAME)" >> $(DESKTOP_FILE)
	@echo "Icon=$(APP_NAME)" >> $(DESKTOP_FILE)
	@echo "Terminal=false" >> $(DESKTOP_FILE)
	@echo "Categories=Utility;Calculator;" >> $(DESKTOP_FILE)
	@chmod 644 $(DESKTOP_FILE)
	@update-desktop-database $(APP_DIR)
	@gtk-update-icon-cache -f -t $(HOME)/.local/share/icons/hicolor/ 2>/dev/null || true
	@killall -SIGUSR1 gnome-panel 2>/dev/null || true
	@printf "\n${GREEN}Installation completed${NC}\n"

_uninstall:
	@rm -f $(HOME)/.local/bin/$(APP_NAME)
	@rm -f $(ICON_FILE)
	@rm -f $(DESKTOP_FILE)
	@update-desktop-database $(APP_DIR)
	@printf "\n${GREEN}Uninstallation completed${NC}\n"
