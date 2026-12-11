#include <stdio.h>
#include <stdlib.h>
#include <gccore.h>
#include <string.h>
#include <ogc/machine/processor.h>
#include <wiiuse/wpad.h>

#include "utils.h"
#include "console_info.h"
#include "3rdparty/otp.h"
#include "menu.h"
#include "otp.h"

void print_otp() {
	struct OtpData otp_data;

	otp_read(&otp_data, 0, sizeof(otp_data));

	subscreen(4);

	char out_str[128];

	printf("boot1 hash: %s\n", bytes_to_str(otp_data.boot1_hash, sizeof(otp_data.boot1_hash), out_str));

	wait_for_pad();
	do_main_menu();
}

	




