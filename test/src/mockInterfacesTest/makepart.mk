LINK_TEST = 1
LIBSDIR += $(TESTFW_HOME)/lib/$(TARGET_ARCH)
LIBS += mock_libc
TEST_SRCS += mock_interfaces_target.c
