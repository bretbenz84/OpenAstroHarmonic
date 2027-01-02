#ifdef OAE_PHONE
// NimBLE-Arduino 1.4.3 automatically deletes an existing bond on repeat
// pairing. Gate new SMP Pairing Requests before that handler runs. Normal
// re-encryption with stored keys does not require a Pairing Request.
#include <nimconfig.h>
#include "nimble/nimble/host/include/host/ble_hs.h"
#include "nimble/nimble/host/src/ble_l2cap_priv.h"
extern bool panelPairingOpen(void);
extern struct ble_l2cap_chan *__real_ble_sm_create_chan(uint16_t);
static ble_l2cap_rx_fn *receiveSmp;
static int guardedReceive(struct ble_l2cap_chan *channel) {
    uint8_t opcode;
    if(!channel->rx_buf || os_mbuf_copydata(channel->rx_buf,0,1,&opcode))
        return BLE_HS_EBADDATA;
    if(opcode==0x01 && !panelPairingOpen()) {
        ble_gap_terminate(channel->conn_handle,BLE_ERR_REM_USER_CONN_TERM);
        return BLE_HS_EREJECT;
    }
    return receiveSmp(channel);
}
struct ble_l2cap_chan *__wrap_ble_sm_create_chan(uint16_t handle) {
    struct ble_l2cap_chan *channel=__real_ble_sm_create_chan(handle);
    if(channel) {
        receiveSmp=channel->rx_fn;
        channel->rx_fn=guardedReceive;
    }
    return channel;
}
#endif
