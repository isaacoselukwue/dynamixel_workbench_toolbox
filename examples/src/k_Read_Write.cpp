/*******************************************************************************
* Copyright 2018 ROBOTIS CO., LTD.
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*******************************************************************************/

/* Authors: Taehun Lim (Darby) */

#include <DynamixelWorkbench.h>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <chrono>

int main(int argc, char *argv[])
{
  const char* port_name = "/dev/ttyUSB0";
  int baud_rate = 57600;
  int dxl_id = 1;
  int failed_count = 0;
  if (argc < 4)
  {
    printf("Please set '-port_name', '-baud_rate', '-dynamixel id' arguments for connected Dynamixels\n");
    return 0;
  }
  else
  {
    port_name = argv[1];
    baud_rate = atoi(argv[2]);
    dxl_id = atoi(argv[3]);
  }

  DynamixelWorkbench dxl_wb;

  const char *log;
  bool result = false;

  uint16_t model_number = 0;

  result = dxl_wb.init(port_name, baud_rate, &log);
  if (result == false)
  {
    printf("%s\n", log);
    printf("Failed to init\n");

    return 0;
  }
  else
    printf("Succeed to init(%d)\n", baud_rate);

  // for(int i = 0; i<100; i++){

    result = dxl_wb.ping(dxl_id, &model_number,&log);
    if (result == false)
    {
      printf("%s\n", log);
      printf("Failed to ping\n");
      failed_count++;
    }
    else
    {
      printf("Succeed to ping %d\n", model_number);
    } 


  //===============================ISAAC


  std::vector<uint8_t> robotis_ids_ = { 10, 11, 12, 6, 7 , 8};
  const std::vector<uint16_t> registers_to_read = {18, 40, 41, 28, 12, 22}; 
  uint16_t data_len = 1;
  uint16_t reg_address = 18;
  uint32_t read_value = 0;


  //to ping left a, b and c
  uint16_t aAxisModelNumber = 0;
  uint16_t bAxisModelNumber = 0;
  uint16_t cAxisModelNumber = 0;
  int axis_ping_retries = 1;
  for(int attempt = 1; attempt <= axis_ping_retries; ++attempt)
  {
    result = dxl_wb.ping(robotis_ids_[0], &aAxisModelNumber, &log);
    if(result)
    {
      printf("A axis pinged. \n");
      break;
    }
    else{
      printf("Failed to ping ID %d: %s\n", robotis_ids_[0], log);
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
  }
  if(!result) printf("A axis not pinged \n");
  //b axis
  for(int attempt = 1; attempt <= axis_ping_retries; ++attempt)
  {
    result = dxl_wb.ping(robotis_ids_[1], &bAxisModelNumber, &log);
    if(result)
    {
      printf("B axis pinged. \n");
      break;
    }
    else{
      printf("Failed to ping ID %d: %s\n", robotis_ids_[1], log);
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
  }
  if(!result) printf("B axis not pinged \n");
  //c axis
  for(int attempt = 1; attempt <= axis_ping_retries; ++attempt)
  {
    result = dxl_wb.ping(robotis_ids_[2], &cAxisModelNumber, &log);
    if(result)
    {
      printf("C axis pinged. \n");
      break;
    }
    else{
      printf("Failed to ping ID %d: %s\n", robotis_ids_[2], log);
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
  }
  if(!result) printf("C axis not pinged \n");

    //vacuum 6
  for(int attempt = 1; attempt <= axis_ping_retries; ++attempt)
  {
    result = dxl_wb.ping(robotis_ids_[3], &cAxisModelNumber, &log);
    if(result)
    {
      printf("Vacuum 6 param pinged. \n");
      break;
    }
    else{
      printf("Failed to ping ID %d: %s\n", robotis_ids_[3], log);
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
  }
  if(!result) printf("Vacuum 6 param not pinged \n");

    //7 axis
  for(int attempt = 1; attempt <= axis_ping_retries; ++attempt)
  {
    result = dxl_wb.ping(robotis_ids_[4], &cAxisModelNumber, &log);
    if(result)
    {
      printf("Vacuum 7 param pinged. \n");
      break;
    }
    else{
      printf("Failed to ping ID %d: %s\n", robotis_ids_[4], log);
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
  }
  if(!result) printf("Vacuum 7 param not pinged \n");

    //c axis
  for(int attempt = 1; attempt <= axis_ping_retries; ++attempt)
  {
    result = dxl_wb.ping(robotis_ids_[5], &cAxisModelNumber, &log);
    if(result)
    {
      printf("Vacuum 8 param axis pinged. \n");
      break;
    }
    else{
      printf("Failed to ping ID %d: %s\n", robotis_ids_[5], log);
      std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
  }
  if(!result) printf("Vacuum 8 param not pinged \n");

  uint32_t error_status = 0;
  result = dxl_wb.readRegister((uint8_t)10, (uint16_t)580, (uint16_t)4, &error_status, &log);
  if (result) {
      std::cout << "Error status: " << error_status << std::endl;
  } else {
      std::cout << "[Error] - Failed to read error status: " << log << std::endl;
  }


  //===============================

  // const char *log = nullptr;
  // bool res = dxl_wb.readRegister(robotis_ids_[4], reg_address, data_len, &read_value, &log);
  // if (!res)
  // {
  //     std::cout << "[Error] - Failed to read register  " << reg_address << " Log: "<< log <<" read value = " << read_value << std::endl;
  // }
  // else
  // {
  //     std::cout << "[Info] - Register address " << reg_address << " to read register with value: " << read_value << std::endl;
  // }
  
  // reg_address = 40;
  // res = dxl_wb.readRegister(robotis_ids_[5], reg_address, data_len, &read_value, &log);
  // if (!res)
  // {
  //     std::cout << "[Error] - Failed to read register  " << reg_address << " Log: "<< log <<" read value = " << read_value << std::endl;
  // }
  // else
  // {
  //     std::cout << "[Info] - Register address " << reg_address << " to read register with value: " << read_value << std::endl;
  // }

  // reg_address = 41;
  // res = dxl_wb.readRegister(robotis_ids_[5], reg_address, data_len, &read_value, &log);
  // if (!res)
  // {
  //     std::cout << "[Error] - Failed to read register  " << reg_address << " Log: "<< log <<" read value = " << read_value << std::endl;
  // }
  // else
  // {
  //     std::cout << "[Info] - Register address " << reg_address << " to read register with value: " << read_value << std::endl;
  // }
  
  // reg_address = 28;
  // res = dxl_wb.readRegister(robotis_ids_[3], reg_address, 4, &read_value, &log);
  // if (!res)
  // {
  //     std::cout << "[Error] - Failed to read register  " << reg_address << " Log: "<< log <<" read value = " << read_value << std::endl;
  // }
  // else
  // {
  //     std::cout << "[Info] - Register address " << reg_address << " to read register with value: " << read_value << std::endl;
  // }
  // uint32_t data;
  // reg_address = 12;
  // res = dxl_wb.readRegister(robotis_ids_[4], reg_address, 2, &data, &log);
  // if (!res)
  // {
  //     std::cout << "[Error] - Failed to read register  " << reg_address << " Log: "<< log <<" read value = " << data << std::endl;
  // }
  // else
  // {
  //     std::cout << "[Info] - Register address " << reg_address << " to read register with value: " << data << std::endl;
  // }
  // printf("About writing to 12 \n");
  // u_int16_t setData = 2500;
  // result = dxl_wb.writeRegister(robotis_ids_[4], 12,2, (uint8_t*) &setData, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed write register 12\n");
  // }
  // else
  // {
  //   printf("Succeed to write register 12\n");
  // }
  // printf("Finished writing 12 new value is below");
  // reg_address = 12;
  // res = dxl_wb.readRegister(robotis_ids_[4], reg_address, 2, &read_value, &log);
  // if (!res)
  // {
  //     std::cout << "[Error] - Failed to read register  " << reg_address << " Log: "<< log <<" read value = " << read_value << std::endl;
  // }
  // else
  // {
  //     std::cout << "[Info] - Register address " << reg_address << " to read register with value: " << read_value << std::endl;
  // }

  // reg_address = 22;
  // res = dxl_wb.readRegister(robotis_ids_[3], reg_address, data_len, &read_value, &log);
  // if (!res)
  // {
  //     std::cout << "[Error] - Failed to read register  " << reg_address << " Log: "<< log <<" read value = " << read_value << std::endl;
  // }
  // else
  // {
  //     std::cout << "[Info] - Register address " << reg_address << " to read register with value: " << read_value << std::endl;
  // }

  // res = dxl_wb.writeRegister(robotis_ids_[3], 12,2, (uint8_t *)2, &log);
  // if (res != COMM_SUCCESS)
  // {
  //     std::cout << "[Error] - Failed to read register address " << reg_address << " with value: "<< 2 <<". Log: "<< log << std::endl;
  // }
  // else
  // {
  //     std::cout << "[Info] - Register address " << reg_address << " to write register with value: " << read_value << std::endl;
  // }
  // std::cout << "After writing -> " << std::endl;
  // reg_address = 28;
  // res = dxl_wb.readRegister(robotis_ids_[3], reg_address, 4, &read_value, &log);
  // if (!res)
  // {
  //     std::cout << "[Error] - Failed to read register  " << reg_address << " Log: "<< log <<" read value = " << read_value << std::endl;
  // }
  // else
  // {
  //     std::cout << "[Info] - Register address " << reg_address << " to read register with value: " << read_value << std::endl;
  // }

  //==============================
  // }
  //  printf("Failed %d/100\n", failed_count);
  // uint32_t get_data;
  // uint32_t set_data = 50;
  // result = dxl_wb.readRegister(dxl_id, 22, 2, &get_data, &log);
  // if (result == false) 
  // {
  //   printf("%s\n", log);
  //   printf("Failed to read register 28\n");
  // }
  // else
  // {
  //   printf("Succeed to read register 28: (value : %d)\n", get_data);
  // }
  // result = dxl_wb.writeRegister(dxl_id, 22,2, (uint8_t *)&set_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed write register 28\n");
  // }
  // else
  // {
  //   printf("Succeed to write register 28\n");
  // }
  // set_data = 40000;
  // result = dxl_wb.readRegister(dxl_id, 28, 4, &get_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to read register 28\n");
  // }
  // else
  // {
  //   printf("Succeed to read register 28: (value : %d)\n", get_data);
  // }
  // result = dxl_wb.writeRegister(dxl_id, 28,4, (uint8_t *)&set_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed write register 28\n");
  // }
  // else
  // {
  //   printf("Succeed to write register 28\n");
  // }

  // set_data = 0;


  // result = dxl_wb.readRegister(dxl_id, 41,1, &get_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to register 40\n");
  // }
  // else
  // {
  //   printf("Succeed to read register: (value : %d)\n", get_data);
  // }
  // result = dxl_wb.writeRegister(dxl_id, 41,1, (uint8_t *)&set_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to Lights On\n");
  // }
  // else
  // {
  //   printf("Succeed to Lights On\n");
  // }


  // set_data = 0;
  // result = dxl_wb.readRegister(dxl_id, 40,1, &get_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to register 40\n");
  // }
  // else
  // {
  //   printf("Succeed to read register: (value : %d)\n", get_data);
  // }
  // result = dxl_wb.writeRegister(dxl_id, 40,1, (uint8_t *)&set_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to Lights On\n");
  // }
  // else
  // {
  //   printf("Succeed to Lights On\n");
  // }

  // result = dxl_wb.readRegister(dxl_id, 32, 4, &get_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to register 40\n");
  // }
  // else
  // {
  //   printf("Succeed to read register: (value : %d)\n", get_data);
  // }
  // //  set_data = 1;

  //   result = dxl_wb.writeRegister(dxl_id, 40,1, (uint8_t *)&set_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to Lights On\n");
  // }
  // else
  // {
  //   printf("Succeed to Lights On\n");
  // }

  // result = dxl_wb.readRegister(dxl_id, 41,1, &get_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to register 41\n");
  // }
  // else
  // {
  //   printf("Succeed to read register: (value : %d)\n", get_data);
  // }



  // set_data = 100;
  // result = dxl_wb.writeRegister(dxl_id, 41 ,1, (uint8_t *)&set_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to set lights level\n");
  // }
  // else
  // {
  //   printf("Succeed to set Lights level\n");
  // }

  // int32_t get_data = 0;
  // result = dxl_wb.itemRead(dxl_id, "Present_Position", &get_data, &log);
  // if (result == false)
  // {
  //   printf("%s\n", log);
  //   printf("Failed to get present position\n");
  // }
  // else
  // {
  //   printf("Succeed to get present position(value : %d)\n", get_data);
  // }

  return 0;
}
