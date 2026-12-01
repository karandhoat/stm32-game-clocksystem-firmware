#ifndef I2C_H_
#define I2C_H_

#include <stdbool.h>
#include "mcu.h"
#include "gpio.h"

typedef struct {
    I2C_TypeDef *iface;
    Pin_t       pinSDA;
    Pin_t       pinSCL;
} I2C_Bus_t;

typedef struct I2C_Xfer_t {
    I2C_Bus_t *bus;
    uint8_t   addr;
    uint8_t   *data;
    int       size;
    bool      stop;
    volatile bool busy;
    struct I2C_Xfer_t *next;
} I2C_Xfer_t;

extern I2C_Bus_t LeafyI2C;

void I2C_Enable(I2C_Bus_t bus);
void I2C_Request(I2C_Xfer_t *p);
void ServiceI2CRequests(void);

#endif /* I2C_H_ */
