#include "ti_msp_dl_config.h"

uint16_t Key_Read(void)
{
	uint16_t temp = 0;
	if(DL_GPIO_readPins(KEY_PORT, KEY_PIN_26_PIN) == 0) temp = 26;
	return temp;

}