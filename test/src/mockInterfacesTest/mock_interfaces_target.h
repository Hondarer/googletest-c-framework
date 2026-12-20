#ifndef MOCK_INTERFACES_TARGET_H
#define MOCK_INTERFACES_TARGET_H

#ifdef __cplusplus
extern "C"
{
#endif

#ifdef _WIN32
    unsigned long mock_interfaces_target(void);
#else
int mock_interfaces_target(void);
#endif

#ifdef __cplusplus
}
#endif
#endif
