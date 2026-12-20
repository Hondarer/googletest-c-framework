LINK_TEST = 1

ifdef PLATFORM_LINUX
    LIBSDIR += $(TESTFW_HOME)/lib/$(TARGET_ARCH)
else ifdef PLATFORM_WINDOWS
    LIBSDIR += $(TESTFW_HOME)/lib/$(TARGET_ARCH)/$(MSVC_CRT_SUBDIR)
endif

LIBS += mock_libc
TEST_SRCS += call_strlen.c
