#ifndef OHOS_INSTALL_PARAM_H
#define OHOS_INSTALL_PARAM_H

#include "stdint.h"

#include <stdbool.h>

/**
* @brief Defines parameters used for application installation, update, or uninstallation.
*/
typedef struct {
    /** Installation or update path of the application */
    int32_t installLocation;

    /** Whether to retain particular data during application uninstallation */
    bool keepData;
} InstallParam;

#endif // OHOS_INSTALL_PARAM_H
/** @} */