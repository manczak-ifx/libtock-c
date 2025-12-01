#include <libtock/tock.h>

#define MOCK_DRIVER_NUM 0x9000A
#define MOCK_EXIST 0x0
#define MOCK_PRINT 0x1

int check_mock_driver_exists(void);
int mock_print(void);

int check_mock_driver_exists(void) {
  syscall_return_t ret = command(MOCK_DRIVER_NUM, MOCK_EXIST, 0, 0);
  return tock_command_return_novalue_to_returncode(ret);
}

int mock_print(void) {
  syscall_return_t ret = command(MOCK_DRIVER_NUM, MOCK_PRINT, 0, 0);
  return tock_command_return_novalue_to_returncode(ret);
}

int main(void) {
    printf("Mock capsule test\n");

    int err = check_mock_driver_exists();
    if  (err < 0) {
        printf("Mock capsule missing");
        return err;
    }

  while (true) {
    mock_print();
    // This delay uses an underlying alarm in the kernel.
    libtocksync_alarm_delay_ms(1000);
  }
}