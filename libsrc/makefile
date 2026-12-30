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

# ディレクトリは 1 つずつ進め、各ディレクトリの中のソースを同時に進める。
# 並列度は、_MAKEFW_RESOLVE_PARALLEL_SHELL が決めて環境変数で各ディレクトリの make へ渡し、
# その make が -j を付けて自分を起動し直す。runner に渡すディレクトリの並列数は、必ず 1 にする。
# ディレクトリも同時に進めると、それぞれが -j を付けて動き、コンパイラの数が並列度を超える。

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
	MAKEFW_SUBDIR_MAKE="$(MAKE)" "$(SHELL)" \
		"$(ROOT_RUNNER)" \
		--app-deps --silent-missing --echo-command --progress \
		1 default $(SUBDIRS)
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
	MAKEFW_SUBDIR_MAKE="$(MAKE)" "$(SHELL)" \
		"$(ROOT_RUNNER)" \
		--app-deps --silent-missing --echo-command --progress \
		1 clean $(SUBDIRS)
endif

.PHONY: test quicktest
test quicktest:
	@$(call _MAKEFW_RESOLVE_PARALLEL_SHELL) \
	MAKEFW_SUBDIR_MAKE="$(MAKE)" "$(SHELL)" \
		"$(ROOT_RUNNER)" \
		--app-deps --silent-missing --echo-command --progress \
		1 $@ $(SUBDIRS)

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
		CONFIG="$$cfg" MSVC_CRT="$$crt" MAKEFW_SUBDIR_MAKE="$(MAKE)" "$(SHELL)" \
			"$(ROOT_RUNNER)" \
			--app-deps --silent-missing --echo-command --progress \
			1 default $(SUBDIRS) || exit $$?; \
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
		CONFIG="$$cfg" MSVC_CRT="$$crt" MAKEFW_SUBDIR_MAKE="$(MAKE)" "$(SHELL)" \
			"$(ROOT_RUNNER)" \
			--app-deps --silent-missing --echo-command --progress \
			1 clean $(SUBDIRS) || exit $$?; \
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
