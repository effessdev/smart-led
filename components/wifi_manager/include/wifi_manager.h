#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

void wifi_manager_init_sta(void);
bool wifi_manager_is_connected(void);

#ifdef __cplusplus
}
#endif
