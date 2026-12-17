#ifndef _TEST_COM_H
#define _TEST_COM_H

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <format_attr.h>

#include <gmock/gmock.h>

using namespace std;

namespace testing
{
extern AssertionResult FileExists(const string &);
extern AssertionResult FileNotExists(const string &);
extern AssertionResult FileContains(const string &, const string &);

constexpr int TRACE_NONE = 0;
constexpr int TRACE_INFO = 1;
constexpr int TRACE_DETAIL = 2;

extern char *allocprintf(TESTFW_PRINTF_FORMAT_STRING const char *, ...) TESTFW_PRINTF_FORMAT(1, 2);
extern char *allocvprintf(TESTFW_PRINTF_FORMAT_STRING const char *, va_list) TESTFW_PRINTF_FORMAT(1, 0);

extern void resetTraceLevel(int = TRACE_NONE);
extern int _getTraceLevel(const char *);
extern void setDefaultTraceLevel(int);
extern void setTraceLevel(const char *, int);

extern string findWorkspaceRoot();
} // namespace testing

#define EXPECT_FILE_NOT_EXISTS(file_path) EXPECT_TRUE(FileNotExists(file_path))

#define EXPECT_FILE_EXISTS(file_path) EXPECT_TRUE(FileExists(file_path))

#define EXPECT_FILE_CONTAINS(file_path, expected_content) EXPECT_TRUE(FileContains(file_path, expected_content))

#define getTraceLevel() _getTraceLevel(__func__)

#endif // _TEST_COM_H
