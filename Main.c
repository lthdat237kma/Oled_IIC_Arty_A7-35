#include "xil_io.h"
#include "xil_printf.h"
#include "sleep.h"
#include "platform.h"

/* =========================
 * OLED TEXT IP BASE ADDRESS
 * =========================
 * LẤY ĐÚNG trong Address Editor (Vivado)
 */
#define OLED_BASE  0x44A00000   

/* =========================
 * OLED REGISTER OFFSET
 * ========================= */
#define REG_POS     0x00   // vị trí ký tự
#define REG_ASCII   0x04   // mã ASCII
#define REG_INVERT  0x08   // 0: thường, 1: đảo màu
#define REG_WE      0x0C   // write enable





/* =========================
 * GHI 1 KÝ TỰ
 * ========================= */
void oled_write_char(u8 pos, char c, u8 invert)
{
    Xil_Out32(OLED_BASE + REG_POS, pos);
    Xil_Out32(OLED_BASE + REG_ASCII, (u32)c);
    Xil_Out32(OLED_BASE + REG_INVERT, invert);
    Xil_Out32(OLED_BASE + REG_WE, 1);
    usleep(1000);
    Xil_Out32(OLED_BASE + REG_WE, 0);
}

/* =========================
 * GHI 1 CHUỖI
 * ========================= */
void oled_write_string(u8 start_pos, const char *str)
{
    u8 pos = start_pos;
    while (*str)
    {
        oled_write_char(pos, *str, 0);
        pos++;
        str++;
    }
}

int main()
{
    init_platform();

    xil_printf("\r\n=============================\r\n");
    xil_printf(" OLED TEXT IP TEST START\r\n");
    xil_printf("=============================\r\n");

    /* Hiển thị DT060105 */
    oled_write_string(0, "DT060105");
    oled_write_string(1, "HTN");
    while (1)
    {
        sleep(1);
    }

    cleanup_platform();
    return 0;
}
