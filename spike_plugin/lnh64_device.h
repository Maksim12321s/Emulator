#ifndef LNH64_DEVICE_H
#define LNH64_DEVICE_H
#include <riscv/sim.h>
#include <vector>
#include <string>

class lnh64_device_t : public abstract_device_t{
public:
  lnh64_device_t(const sim_t *sim, reg_t base, size_t size, uint32_t num_leds);

  bool load(reg_t addr, size_t len, uint8_t* bytes) override;
  bool store(reg_t addr, size_t len, const uint8_t* bytes) override;
  size_t size() override;

private:
  const sim_t* sim;
  reg_t base_addr;
  size_t dev_size;
  uint32_t num_lnh;
  uint32_t lnh_state;
};



#endif