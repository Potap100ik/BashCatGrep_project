SUBDIRS = cat grep

.PHONY: all clean rebuild cat_h grep_h test-all review

all: cat_h grep_h

test-all: test-cat_h test-grep_h

# пересборка проекта заново
rebuild:
	for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir rebuild; \
	done

# удаление всех объектных файлов
clean:
	@for dir in $(SUBDIRS); do \
		$(MAKE) -C $$dir clean; \
	done

# форматирование всего кода (clang)
format:
	$(MAKE) -C cat format
	$(MAKE) -C grep format

valgrind:
	$(MAKE) -C cat valgrind
	$(MAKE) -C grep valgrind

# ----------------------------
# 	cat_h
# ----------------------------
 
cat_h:
	$(MAKE) -C cat

test-cat_h:
	$(MAKE) -C cat test

clean-cat:
	$(MAKE) -C cat clean

# ----------------------------
# 	grep_h
# ----------------------------

grep_h:
	$(MAKE) -C grep

test-grep_h:
	$(MAKE) -C grep test

clean-grep:
	$(MAKE) -C grep clean