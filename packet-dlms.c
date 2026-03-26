#include <epan/packet.h>
#include <epan/proto.h>
#include <epan/config.h>

#include "dlms.h"

/* Forward declarations */
void proto_register_dlms(void);
void proto_reg_handoff_dlms(void);

#ifndef VERSION
#define VERSION "0.9.0"
#endif

/* ---- Required plugin metadata symbols ---- */
WS_DLL_PUBLIC_DEF const gchar plugin_version[]  = VERSION;
WS_DLL_PUBLIC_DEF const gchar plugin_release[]  = "initial";
WS_DLL_PUBLIC_DEF const int   plugin_want_major = WIRESHARK_VERSION_MAJOR;
WS_DLL_PUBLIC_DEF const int   plugin_want_minor = WIRESHARK_VERSION_MINOR;

/* Wireshark entry point: register our protocol and handoff */
WS_DLL_PUBLIC void plugin_register(void)
{
    static proto_plugin plug;
    plug.register_protoinfo = proto_register_dlms;
    plug.register_handoff   = proto_reg_handoff_dlms;
    proto_register_plugin(&plug);
}

/* ---- Wrappers that Wireshark calls; they forward to your C++ ---- */
void proto_register_dlms(void)
{
    dlms_register_protoinfo();
}

void proto_reg_handoff_dlms(void)
{
    dlms_reg_handoff();
}
