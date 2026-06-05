#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

typedef struct
{
    uint8_t deviceOnline;
    uint8_t deviceError;
    uint8_t deviceLowBattery;
    uint8_t deviceUpdating;
    uint8_t deviceOffline;
} DevicesStatus;

typedef enum
{
    ONLINE      = 1 << 0,
    ERROR       = 1 << 1,
    LOW_BATTERY = 1 << 2,
    UPDATING    = 1 << 3
} DeviceFlags;

DevicesStatus* analyze_devices(const uint8_t *devices, size_t count, DevicesStatus *result)
{
    for (size_t i = 0; i < count; i++){
        if (devices[i] & ONLINE)
        {
            result->deviceOnline++;
        }
        if (devices[i] & ERROR)
        {
            result->deviceError++;
        }
        if (devices[i] & LOW_BATTERY)
        {
            result->deviceLowBattery++;
        }
        if (devices[i] & UPDATING)
        {
            result->deviceUpdating++;
        }
        if (!devices[i])
        {
            result->deviceOffline++;
        }
        
    }
    return result;
}

int main()
{
    uint8_t entrydevices[] = 
    {
    0b00000001,
    0b00000101,
    0b00001011,
    0b00000000,
    0b00000010
    };

    DevicesStatus test = {0};
    analyze_devices(entrydevices, sizeof(entrydevices)/sizeof(entrydevices[0]), &test);

    printf("ONLINE: %d\n ERROR: %d\n LOW_BATTERY: %d\n UPDATING: %d\n OFFLINE: %d\n", test.deviceOnline, test.deviceError, test.deviceLowBattery, test.deviceUpdating, test.deviceOffline);
    return 0;
}