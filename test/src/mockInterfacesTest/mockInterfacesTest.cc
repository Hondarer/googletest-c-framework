#include <testfw.h>
#include "mock_interfaces_target.h"
#ifdef _WIN32
    #include <mock_iphlpapi.h>
#else
    #include <mock_ifaddrs.h>
#endif

using namespace testing;

TEST(mockInterfacesTest, intercepts_interface_calls)
{
    // Arrange
#ifdef _WIN32
    Mock_iphlpapi mock;

    // Pre-Assert
    // [Pre-Assert確認_正常系] - GetAdaptersAddresses() に IPv4 と呼び出し元が渡ること。
    // [Pre-Assert手順] - GetAdaptersAddresses() から ERROR_NO_DATA を返す。
    EXPECT_CALL(mock, GetAdaptersAddresses(NotNull(), Gt(0), StrEq("mock_interfaces_target"), AF_INET, 0, nullptr,
                                           nullptr, NotNull()))
        .WillOnce(Return(ERROR_NO_DATA));
#else
    Mock_ifaddrs mock;
    struct ifaddrs item{};

    // Pre-Assert
    // [Pre-Assert確認_正常系] - getifaddrs() に呼び出し元が渡ること。
    // [Pre-Assert手順] - getifaddrs() から一覧を返す。
    EXPECT_CALL(mock, getifaddrs(NotNull(), Gt(0), StrEq("mock_interfaces_target"), NotNull()))
        .WillOnce(DoAll(SetArgPointee<3>(&item), Return(0)));
    // [Pre-Assert確認_正常系] - freeifaddrs() に取得した一覧が渡ること。
    // [Pre-Assert手順] - freeifaddrs() からテスト用の一覧を解放せずに戻る。
    EXPECT_CALL(mock, freeifaddrs(NotNull(), Gt(0), StrEq("mock_interfaces_target"), &item)).WillOnce(Return());
#endif

    // Act
    auto result = mock_interfaces_target(); // [手順] - mock_interfaces_target() を呼び出す。

    // Assert
#ifdef _WIN32
    EXPECT_EQ(ERROR_NO_DATA, result); // [確認_正常系] - 指定したエラーが返ること。
#else
    EXPECT_EQ(0, result); // [確認_正常系] - 取得が成功すること。
#endif
}

#ifndef _WIN32
TEST(mockInterfacesTest, skips_release_on_failure)
{
    // Arrange
    Mock_ifaddrs mock;

    // Pre-Assert
    // [Pre-Assert確認_異常系] - getifaddrs() が 1 回呼ばれること。
    // [Pre-Assert手順] - getifaddrs() から失敗を返す。
    EXPECT_CALL(mock, getifaddrs(_, _, _, _)).WillOnce(Return(-1));
    // [Pre-Assert確認_異常系] - freeifaddrs() が呼ばれないこと。
    EXPECT_CALL(mock, freeifaddrs(_, _, _, _)).Times(0);

    // Act
    int result = mock_interfaces_target(); // [手順] - mock_interfaces_target() を呼び出す。

    // Assert
    EXPECT_EQ(-1, result); // [確認_異常系] - 失敗が呼び出し元に伝わること。
}
#endif
