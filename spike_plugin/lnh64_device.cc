#include "lnh64_device.h"
#include <cstring>
#include <sstream>
#include <cstdio>
#include <algorithm>
#include <vector>

static constexpr uint32_t LNH64BASE_DEFAULT = 0x60000000;
static constexpr reg_t LNH64_SIZE = 32 * 8;

static uint8_t data[32];

lnh64_device_t::lnh64_device_t(const sim_t* sim, reg_t base, size_t size, uint32_t num) : 
    sim(sim),
    base_addr(base),
    dev_size(size),
    num_lnh(num_lnh),
    lnh_state(0)
{
  printf("LNH64 device Initialized\n");
}

bool lnh64_device_t::load(reg_t addr, size_t len, uint8_t* bytes){
    printf("lnh::load from address: 0x%lx, length: %zu\n",base_addr + addr, len);
   
    return true;
}

bool lnh64_device_t::store(reg_t addr, size_t len, const uint8_t* bytes){
    
    if(bytes == nullptr) return false;
    uint64_t val = 0;
    memcpy(&data,bytes,len*sizeof(uint8_t));
    for(int i = 0; i < len; ++i){
      val += (bytes[i] << 8*i);
    }
    printf("lnh::stored to address: 0x%lx, offset:0x%lx, length: %zu, val: 0x%lx \n",base_addr + addr,addr, len, val);
    return true;
} 

size_t lnh64_device_t::size(){
    return dev_size; 
}

lnh64_device_t* lnh_parse_from_fdt(const void* fdt, const sim_t *sim, reg_t *base, const std::vector<std::string> &args){
  if(args.size() < 3){
    *base = LNH64BASE_DEFAULT;
    reg_t size = LNH64_SIZE;
    uint32_t num = 1;
    return new lnh64_device_t(sim, *base, size, num);
  }else{
    try{
    *base = std::stoull(args[0],nullptr, 0);
    reg_t size = std::stoull(args[1], nullptr, 0);
    uint32_t num = std::stoull(args[2], nullptr, 0);
    return new lnh64_device_t(sim, *base, size, num);
  }catch(const std::exception& e){
    fprintf(stderr, "Error parsing lnh device params: %s\n", e.what());
    return nullptr;
  }
  }
  
}
std::string lnh_generate_dts(const sim_t *sim, const std::vector<std::string> &args){
  std::ostringstream s;
  reg_t base = LNH64BASE_DEFAULT;
  reg_t size = LNH64_SIZE;
  uint8_t num = 1;
  if(args.size() >= 3){
    base = std::stoull(args[0], nullptr, 0);
    size = std::stoull(args[1], nullptr, 0);
    num = std::stoull(args[2], nullptr, 0);
  }

  s << std::hex
    << "    lnh@" << base << " {\n"
    << "      compatible = \"lnh\";\n"
    << "      reg = <0x0 0x" << base << " 0x0 0x" << size << ">;\n"
    << std::dec
    << "      num-lnh = <" << num << ">;\n"
    << std::hex
    << "      spike,plugin-params = \"0x" << base << ",0x" << size << "," << std::dec << num << "\";\n"
    << "    };\n";
  
  return s.str();

}


REGISTER_DEVICE(lnh64_device, lnh_parse_from_fdt, lnh_generate_dts);