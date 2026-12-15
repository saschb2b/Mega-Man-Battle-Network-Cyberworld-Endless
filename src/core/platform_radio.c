#include "platform_radio.h"

#if defined(__ANDROID__)
#include "android_call.h"

static int current_link(uint32_t *address) {
	AndroidCall c;
	if (!android_call_begin(&c, "radioLink", "()J")) return 0;
	uint64_t link = (uint64_t)(*c.env)->CallLongMethod(c.env, c.activity, c.m);
	if (!android_call_end(&c)) return 0;
	*address = (uint32_t)link;
	return (int)(link >> 32);
}

#elif defined(__linux__) && !defined(__EMSCRIPTEN__)
#include <arpa/inet.h>
#include <ifaddrs.h>
#include <stdio.h>
#include <string.h>

/* The per-interface counters of the local driver. Carrier excludes
 * unassociated adapters that still report their last signal level. */
static int strength(const char *name) {
	char path[128], line[256];
	snprintf(path, sizeof path, "/sys/class/net/%s/carrier", name);
	FILE *f = fopen(path, "r");
	if (!f) return 0;
	int carrier = fgetc(f);
	fclose(f);
	if (carrier != '1') return 0;
	f = fopen("/proc/net/wireless", "r");
	if (!f) return 0;
	int result = 0;
	while (fgets(line, sizeof line, f)) {
		char iface[64];
		int dbm;
		if (sscanf(line, " %63[^:]: %*s %*s %d", iface, &dbm) != 2 || strcmp(iface, name)) continue;
		result = dbm > -10 || dbm < -110 ? 2 : dbm <= -75 ? 1 : dbm >= -55 ? 3 : 2;
		break;
	}
	fclose(f);
	return result;
}

static int current_link(uint32_t *address) {
	struct ifaddrs *list;
	if (getifaddrs(&list)) return 0;
	int bars = 0;
	for (const struct ifaddrs *i = list; i && !bars; i = i->ifa_next) {
		if (!i->ifa_addr || i->ifa_addr->sa_family != AF_INET) continue;
		bars = strength(i->ifa_name);
		if (bars) *address = ntohl(((const struct sockaddr_in *)i->ifa_addr)->sin_addr.s_addr);
	}
	freeifaddrs(list);
	return bars;
}

#elif defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iphlpapi.h>
#include <stdlib.h>

/* Adapter type and operational state only. Use the middle wiring
 * where the platform doesn't report signal quality. */
static int current_link(uint32_t *address) {
	ULONG len = 0;
	ULONG flags = GAA_FLAG_SKIP_ANYCAST | GAA_FLAG_SKIP_MULTICAST | GAA_FLAG_SKIP_DNS_SERVER | GAA_FLAG_SKIP_FRIENDLY_NAME;
	if (GetAdaptersAddresses(AF_INET, flags, NULL, NULL, &len) != ERROR_BUFFER_OVERFLOW) return 0;
	IP_ADAPTER_ADDRESSES *list = malloc(len);
	if (!list) return 0;
	if (!GetAdaptersAddresses(AF_INET, flags, NULL, list, &len)) {
		for (const IP_ADAPTER_ADDRESSES *i = list; i; i = i->Next) {
			if (i->IfType != IF_TYPE_IEEE80211 || i->OperStatus != IfOperStatusUp || !i->FirstUnicastAddress) continue;
			const struct sockaddr_in *v4 = (const struct sockaddr_in *)i->FirstUnicastAddress->Address.lpSockaddr;
			*address = ntohl(v4->sin_addr.s_addr);
			break;
		}
	}
	free(list);
	return *address ? 2 : 0;
}
#else
static int current_link(uint32_t *address) { (void)address; return 0; }
#endif

int platform_radio(uint32_t *address) {
	uint32_t local = 0;
	int bars = current_link(&local);
	if (address) *address = local;
	return bars;
}
