#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/modbus/modbus.h>

LOG_MODULE_REGISTER(controllable_relay, LOG_LEVEL_INF);

#define RELAY_0_NODE DT_ALIAS(relay_0)
#define RELAY_1_NODE DT_ALIAS(relay_1)
#define MODBUS_RELAY_NODE DT_ALIAS(modbus_relay)
#define MODBUS_LEVEL_SENSOR_NODE DT_ALIAS(modbus_relay)

static int level_sensor_iface;

static const struct gpio_dt_spec relay_0 =
    GPIO_DT_SPEC_GET(RELAY_0_NODE, gpios);
static const struct gpio_dt_spec relay_1 =
    GPIO_DT_SPEC_GET(RELAY_1_NODE, gpios);

static int coil_rd(uint16_t addr, bool *state) {
  LOG_INF("Coil read, addr %u, %d", addr, (int)*state);

  return 0;
}

static int coil_wr(uint16_t addr, bool state) {

  LOG_INF("Coil write, addr %u, %d", addr, (int)state);

  return 0;
}

static int holding_reg_rd(uint16_t addr, uint16_t *reg) {
  switch (addr) {
  case 0x00:
    *reg = gpio_pin_get(relay_0.port, relay_0.pin) != 0;
    break;
  case 0x10:
    *reg = gpio_pin_get(relay_1.port, relay_1.pin) != 0;
    break;
  default:
    break;
  }
  LOG_INF("Holding register read, addr %u", addr);

  return 0;
}

static int holding_reg_wr(uint16_t addr, uint16_t reg) {
  //? enforcing that only value 0 and 1 are allowed and all other values are
  // ignored.
  if (reg != 0 && reg != 1) {
    goto return_holding_reg_wr;
  }

  switch (addr) {
  case 0x00:
    gpio_pin_set(relay_0.port, relay_0.pin, reg);
    break;
  case 0x01:
    gpio_pin_toggle(relay_0.port, relay_0.pin);
    break;
  case 0x10:
    gpio_pin_set(relay_1.port, relay_1.pin, reg);
    break;
  case 0x11:
    gpio_pin_toggle(relay_1.port, relay_1.pin);
    break;
  default:
    break;
  }
  LOG_INF("Holding register write, addr %u", addr);

return_holding_reg_wr:
  return 0;
}

static struct modbus_user_callbacks mbs_cbs = {
    .coil_rd = coil_rd,
    .coil_wr = coil_wr,
    .holding_reg_rd = holding_reg_rd,
    .holding_reg_wr = holding_reg_wr,
};

static const struct modbus_iface_param server_param = {
    .mode = MODBUS_MODE_RTU,
    .server =
        {
            .user_cb = &mbs_cbs,
            .unit_id = 1,
        },
    .serial = {.baud = 9600,
               .parity = UART_CFG_PARITY_NONE,
               .stop_bits = UART_CFG_STOP_BITS_1},
};

static int init_modbus_server(void) {
  const char iface_name[] = {DEVICE_DT_NAME(MODBUS_RELAY_NODE)};
  int iface;

  iface = modbus_iface_get_by_name(iface_name);

  if (iface < 0) {
    LOG_ERR("Failed to get iface index for %s", iface_name);
    return iface;
  }

  return modbus_init_server(iface, server_param);
}

static const struct modbus_iface_param level_sensor_client_param = {
    .mode = MODBUS_MODE_RTU,
    .rx_timeout = 5000,
    .serial = {.baud = 9600,
               .parity = UART_CFG_PARITY_NONE,
               .stop_bits = UART_CFG_STOP_BITS_1},
};

static int init_modbus_client(void) {
  const char iface_level_sensor_name[] = {
      DEVICE_DT_NAME(MODBUS_LEVEL_SENSOR_NODE)};

  level_sensor_iface = modbus_iface_get_by_name(iface_level_sensor_name);

  if (level_sensor_iface < 0) {
    LOG_ERR("Failed to get iface index for %s", iface_level_sensor_name);
    return level_sensor_iface;
  }

  return modbus_init_server(level_sensor_iface, level_sensor_client_param);
}

int main(void) {
  int ret = 0;

  if (!gpio_is_ready_dt(&relay_0) || !gpio_is_ready_dt(&relay_1)) {
    LOG_ERR("Error initializing the gpios for the relays, Restarting now:)\n");
    return ret;
  }

  ret = gpio_pin_configure_dt(&relay_0, GPIO_OUTPUT_INACTIVE);
  if (ret < 0) {
    return ret;
  }
  ret = gpio_pin_configure_dt(&relay_1, GPIO_OUTPUT_INACTIVE);
  if (ret < 0) {
    return ret;
  }
  ret = init_modbus_server();

  if (ret) {
    LOG_ERR("Modbus RTU server initialization failed");
  }

  ret = init_modbus_client();

  if (ret) {
    LOG_ERR("Modbus RTU client initialization failed");
  }

  return ret;
}
