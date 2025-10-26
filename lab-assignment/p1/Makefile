# Default values
SOURCE ?= $(HOME)/documents
DEST ?= $(HOME)/backups
INTERVAL ?= 3600
COUNT ?= 5

.PHONY: run clean

run:
	@chmod +x backup.sh
	@echo "Starting backup service..."
	@echo "Source: $(SOURCE)"
	@echo "Destination: $(DEST)"
	@echo "Interval: $(INTERVAL)s"
	@echo "Max backups: $(COUNT)"
	@./backup.sh -s "$(SOURCE)" -d "$(DEST)" -i "$(INTERVAL)" -c "$(COUNT)"

clean:
	@echo "Cleaning up backup directory: $(DEST)"
	@rm -rf $(DEST)/backup_*.tar.gz

test:
	@mkdir -p test_source test_dest
	@echo "Test file $(shell date)" > test_source/test.txt
	@./backup.sh -s test_source -d test_dest -i 10 -c 3
	@# This will run until manually stopped (Ctrl+C)