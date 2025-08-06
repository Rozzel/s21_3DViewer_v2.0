PACKAGE_NAME=3DViewer-2.0
TAR_FILE=$(PACKAGE_NAME).tar.gz

_dist_prepare:
	@mkdir -p ../dist/$(PACKAGE_NAME)
	@cp -r . ../dist/$(PACKAGE_NAME)/

_dist_archive:
	@cd ../dist && tar -czvf $(TAR_FILE) $(PACKAGE_NAME) > /dev/null
	@rm -rf ../dist/$(PACKAGE_NAME)
	@echo "Dist package created: dist/$(TAR_FILE)"
