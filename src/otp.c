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

	printf("boot1 hash: %s",  bytes_to_str(otp_data.boot1_hash, sizeof(otp_data.boot1_hash), out_str));
	text_newline();
	printf("common key: %s",  bytes_to_str(otp_data.common_key, sizeof(otp_data.common_key), out_str));
	text_newline();
	printf("NG id:      %s",  bytes_to_str(otp_data.ng_id,      sizeof(otp_data.ng_id),      out_str));\
	text_newline();
	printf("NG privkey: %s",  bytes_to_str(otp_data.ng_privkey, sizeof(otp_data.ng_privkey), out_str));
	text_newline();
	printf("NAND HMAC:  %s",  bytes_to_str(otp_data.nand_hmac,  sizeof(otp_data.nand_hmac),  out_str));
	text_newline();
	printf("NAND key:   %s",  bytes_to_str(otp_data.nand_key,   sizeof(otp_data.nand_key),   out_str));
	text_newline();
	printf("RNG seed:   %s",  bytes_to_str(otp_data.rng_seed,   sizeof(otp_data.rng_seed),   out_str));
	text_newline();
	printf("flags:      %s",  bytes_to_str(otp_data.flags,      sizeof(otp_data.flags),      out_str));

	text_newline();
	text_newline();

	printf("-> ");
	print_color(INVERTED, "Exit");

	wait_for_pad();
	do_main_menu();
}

	




