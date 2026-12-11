#ifndef _OTP_H_
#define _OTP_H_

struct OtpData {
    u8 boot1_hash[0x14];   
    u8 common_key[0x10];   
    u8 ng_id[0x04];        
    union {                
        u8 ng_privkey[0x1e];
        struct {
            u8 _ng_pad[0x1c];   
            u8 nand_hmac[0x14]; 
        };
    };
    u8 nand_key[0x10];     
    u8 rng_seed[0x10];     
    u8 flags[0x08];        
};  

    void print_otp();

#endif