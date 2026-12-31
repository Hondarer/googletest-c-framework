SUBDIRS = $(wildcard */)

MAKEFW_HOME ?= $(CURDIR)/../../makefw
MAKEFW_HOME := $(subst \,/,$(MAKEFW_HOME))
_makefw_empty :=
_makefw_space := $(_makefw_empty) $(_makefw_empty)
_makefw_escape_path = $(subst $(_makefw_space),\$(_makefw_space),$(1))
include $(call _makefw_escape_path,$(MAKEFW_HOME)/makefiles/_path_functions.mk)
MAKEFW_HOME := $(call _makefw_path_abspath,$(MAKEFW_HOME))
ROOT_RUNNER = $(MAKEFW_HOME)/bin_internal/run_ordered_subdir_target.sh

# "#!/bin/bash" のスクリプトを "$(SHELL)" で起動すると shebang は使われない。
# make の既定は /bin/sh なので、ここで bash を指定する。
SHELL := /bin/bash

include $(call _makefw_escape_path,$(MAKEFW_HOME)/makefiles/_parallel.mk)
MAKEFW_ALLOW_JOB_FALLBACK := 1

# ソースの多いディレクトリ。1 つずつ進め、中のソース (MSVC ではソースの組) を同時に進める。
# それ以外は、先にディレクトリを同時に進め、中のソース (MSVC ではソースの組) は 1 つずつ進める。
# どちらも、同時に動くコンパイラの数は、_MAKEFW_RESOLVE_PARALLEL_SHELL が決めた並列度 (MSVC では /MP との積) を超えない。
# ディレクトリとソースの両方を同時に進めると、コンパイラの数が並列度を超える。
LARGE_SUBDIRS := $(filter mock_libc/,$(SUBDIRS))
SMALL_SUBDIRS := $(filter-out $(LARGE_SUBDIRS),$(SUBDIRS))

# _MAKEFW_RESOLVE_PARALLEL_SHELL の後で使う。$(1) は各ディレクトリで実行するターゲットである。
define _RUN_SUBDIRS_SHELL
JOBS_EFFECTIVE=1 MAKEFW_SUBDIR_MAKE="$(MAKE)" "$(SHELL)" "$(ROOT_RUNNER)" \
		--app-deps --silent-missing --echo-command --progress \
		"$${jobs:-1}" $(1) $(SMALL_SUBDIRS) && \
	MAKEFW_SUBDIR_MAKE="$(MAKE)" "$(SHELL)" "$(ROOT_RUNNER)" \
		--app-deps --silent-missing --echo-command --progress \
		1 $(1) $(LARGE_SUBDIRS)
endef

.DEFAULT_GOAL := default

.PHONY: default
ifeq ($(OS),Windows_NT)
    # Windows: 4 種類のランタイム ライブラリをビルド
    # Windows: build all 4 runtime library variants.
default:
	@$(MAKE) build-all-windows
else
    # Linux: 通常ビルド
    # Linux: normal build.
default:
	@$(call _MAKEFW_RESOLVE_PARALLEL_SHELL) \
	$(call _RUN_SUBDIRS_SHELL,default)
endif

.PHONY: clean
ifeq ($(OS),Windows_NT)
    # Windows: 4 種類のランタイム ライブラリをクリーン
    # Windows: clean all 4 runtime library variants.
clean:
	@$(MAKE) clean-all-windows
else
    # Linux: 通常クリーン
    # Linux: normal clean.
clean:
	@$(call _MAKEFW_RESOLVE_PARALLEL_SHELL) \
	$(call _RUN_SUBDIRS_SHELL,clean)
endif

.PHONY: test quicktest
test quicktest:
	@$(call _MAKEFW_RESOLVE_PARALLEL_SHELL) \
	$(call _RUN_SUBDIRS_SHELL,$@)

# Windows 用: ビルド・クリーン対象のランタイム ライブラリ種別 (既定は 4 種類すべて)
# Runtime library variants to build/clean on Windows (all 4 variants by default).
TESTFW_WINDOWS_VARIANTS ?= md mdd mt mtd

# Windows 用: 指定されたランタイム ライブラリをビルド
# Build specified runtime library variants for Windows.
.PHONY: build-all-windows
build-all-windows:
	@$(call _MAKEFW_RESOLVE_PARALLEL_SHELL) \
	for variant in $(TESTFW_WINDOWS_VARIANTS); do \
		case "$$variant" in \
			md)  cfg=RelWithDebInfo; crt=shared ;; \
			mdd) cfg=Debug;          crt=shared ;; \
			mt)  cfg=RelWithDebInfo; crt=static ;; \
			mtd) cfg=Debug;          crt=static ;; \
			*)   echo "ERROR: Unknown TESTFW_WINDOWS_VARIANTS entry: $$variant" >&2; exit 1 ;; \
		esac; \
		export CONFIG="$$cfg" MSVC_CRT="$$crt"; \
		{ $(call _RUN_SUBDIRS_SHELL,default); } || exit $$?; \
	done

# Windows 用: 指定されたランタイム ライブラリをクリーン
# Clean specified runtime library variants for Windows.
.PHONY: clean-all-windows
clean-all-windows:
	@$(call _MAKEFW_RESOLVE_PARALLEL_SHELL) \
	for variant in $(TESTFW_WINDOWS_VARIANTS); do \
		case "$$variant" in \
			md)  cfg=RelWithDebInfo; crt=shared ;; \
			mdd) cfg=Debug;          crt=shared ;; \
			mt)  cfg=RelWithDebInfo; crt=static ;; \
			mtd) cfg=Debug;          crt=static ;; \
			*)   echo "ERROR: Unknown TESTFW_WINDOWS_VARIANTS entry: $$variant" >&2; exit 1 ;; \
		esac; \
		export CONFIG="$$cfg" MSVC_CRT="$$crt"; \
		{ $(call _RUN_SUBDIRS_SHELL,clean); } || exit $$?; \
	done

.PHONY: $(SUBDIRS)
$(SUBDIRS) :
	@if [ -f $@/makefile ]; then \
		if [ -n "$(filter-out $(SUBDIRS),$(MAKECMDGOALS))" ]; then \
			echo $(MAKE) -C $@ $(filter-out $(SUBDIRS),$(MAKECMDGOALS)); \
			$(MAKE) -C $@ $(filter-out $(SUBDIRS),$(MAKECMDGOALS)) || exit 1; \
		else \
			echo $(MAKE) -C $@; \
			$(MAKE) -C $@ || exit 1; \
		fi; \
	else \
		:; # echo "Skipping directory '$@' (no makefile)"; \
	fi
