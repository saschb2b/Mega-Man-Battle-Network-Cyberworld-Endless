// A DS without a screen or a sound card: runs a cartridge and writes down what
// its sound driver tells the sound unit, what it asks of it and what the unit
// mixes, for tools/dslab/check.py. A research tool, never shipped.
//
//   dshost ROM SECONDS PATCH LOG MIX [KEYS]
//
// PATCH: lines "offset hexbytes" put on the loaded image, never on the file.
// KEYS: what is pressed when, for four frames: "3@5,3@8" is START (bit 3 of
// the DS's keys) at 5 and 8 seconds, past the opening to the title, and what
// is pressed without them.
#include <condition_variable>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

#include "Args.h"
#include "NDS.h"
#include "NDSCart.h"
#include "Platform.h"
#include "SPU.h"

using namespace melonDS;

// (hooks.py)
extern void (*spu_told)(u32 addr, u32 val, int size);
extern void (*spu_asked)(int channel, bool sounds);
extern void (*spu_mixed)(s16 left, s16 right);

static FILE *writes, *mix;
static NDS* console;
static u32 mixed;

// a write, or a question with `size` 0 and its answer in `value`
struct Record {
	u64 clock;
	u32 mixed, value;
	u16 addr, size;
};

static void record(u32 addr, u32 value, int size) {
	Record r{console->ARM7Timestamp, mixed, value, (u16)addr, (u16)size};
	fwrite(&r, 20, 1, writes);
}
static void told(u32 addr, u32 value, int size) { record(addr, value, size); }
static void asked(int channel, bool sounds) { record((u32)channel, sounds, 0); }
static void mixes(s16 left, s16 right) {
	s16 pair[2] = {left, right};
	mixed++;
	fwrite(pair, 4, 1, mix);
}

// ---- what the emulator asks of the machine it runs on: threads alone ----

namespace melonDS::Platform {
struct Thread { std::thread t; };
Thread* Thread_Create(std::function<void()> f) { return new Thread{std::thread(f)}; }
void Thread_Wait(Thread* t) { if (t->t.joinable()) t->t.join(); }
void Thread_Free(Thread* t) { Thread_Wait(t); delete t; }
struct Semaphore { std::mutex m; std::condition_variable c; int n = 0; };
Semaphore* Semaphore_Create() { return new Semaphore; }
void Semaphore_Free(Semaphore* s) { delete s; }
void Semaphore_Reset(Semaphore* s) { std::lock_guard<std::mutex> l(s->m); s->n = 0; }
void Semaphore_Wait(Semaphore* s) {
	std::unique_lock<std::mutex> l(s->m);
	s->c.wait(l, [&] { return s->n > 0; });
	s->n--;
}
bool Semaphore_TryWait(Semaphore* s, int ms) {
	std::unique_lock<std::mutex> l(s->m);
	if (!s->c.wait_for(l, std::chrono::milliseconds(ms), [&] { return s->n > 0; })) return false;
	s->n--;
	return true;
}
void Semaphore_Post(Semaphore* s, int count) {
	std::lock_guard<std::mutex> l(s->m);
	s->n += count;
	s->c.notify_all();
}
struct Mutex { std::mutex m; };
Mutex* Mutex_Create() { return new Mutex; }
void Mutex_Free(Mutex* m) { delete m; }
void Mutex_Lock(Mutex* m) { m->m.lock(); }
void Mutex_Unlock(Mutex* m) { m->m.unlock(); }
bool Mutex_TryLock(Mutex* m) { return m->m.try_lock(); }

void SignalStop(StopReason, void*) { fprintf(stderr, "dshost: the console stopped\n"); exit(1); }
void Log(LogLevel level, const char* fmt, ...) {
	if (level < LogLevel::Error) return;
	va_list a;
	va_start(a, fmt);
	vfprintf(stderr, fmt, a);
	va_end(a);
}
std::string GetLocalFilePath(const std::string& f) { return f; }
FileHandle* OpenFile(const std::string&, FileMode) { return nullptr; }
FileHandle* OpenLocalFile(const std::string&, FileMode) { return nullptr; }
bool FileExists(const std::string&) { return false; }
bool LocalFileExists(const std::string&) { return false; }
bool CheckFileWritable(const std::string&) { return false; }
bool CheckLocalFileWritable(const std::string&) { return false; }
bool CloseFile(FileHandle*) { return true; }
bool IsEndOfFile(FileHandle*) { return true; }
bool FileReadLine(char*, int, FileHandle*) { return false; }
u64 FilePosition(FileHandle*) { return 0; }
bool FileSeek(FileHandle*, s64, FileSeekOrigin) { return false; }
void FileRewind(FileHandle*) {}
u64 FileRead(void*, u64, u64, FileHandle*) { return 0; }
bool FileFlush(FileHandle*) { return true; }
u64 FileWrite(const void*, u64, u64, FileHandle*) { return 0; }
u64 FileWriteFormatted(FileHandle*, const char*, ...) { return 0; }
u64 FileLength(FileHandle*) { return 0; }
void Sleep(u64) {}
u64 GetMSCount() { return 0; }
u64 GetUSCount() { return 0; }
void WriteNDSSave(const u8*, u32, u32, u32, void*) {}
void WriteGBASave(const u8*, u32, u32, u32, void*) {}
void WriteFirmware(const Firmware&, u32, u32, void*) {}
void WriteDateTime(int, int, int, int, int, int, void*) {}
void MP_Begin(void*) {}
void MP_End(void*) {}
int MP_SendPacket(u8*, int, u64, void*) { return 0; }
int MP_RecvPacket(u8*, u64*, void*) { return 0; }
int MP_SendCmd(u8*, int, u64, void*) { return 0; }
int MP_SendReply(u8*, int, u64, u16, void*) { return 0; }
int MP_SendAck(u8*, int, u64, void*) { return 0; }
int MP_RecvHostPacket(u8*, u64*, void*) { return 0; }
u16 MP_RecvReplies(u8*, u64, u16, void*) { return 0; }
int Net_SendPacket(u8*, int, void*) { return 0; }
int Net_RecvPacket(u8*, void*) { return 0; }
void Camera_Start(int, void*) {}
void Camera_Stop(int, void*) {}
void Camera_CaptureFrame(int, u32*, int, int, bool, void*) {}
void Mic_Start(void*) {}
void Mic_Stop(void*) {}
int Mic_ReadInput(s16*, int, void*) { return 0; }
AACDecoder* AAC_Init() { return nullptr; }
void AAC_DeInit(AACDecoder*) {}
bool AAC_Configure(AACDecoder*, int, int) { return false; }
bool AAC_DecodeFrame(AACDecoder*, const void*, int, void*, int) { return false; }
bool Addon_KeyDown(KeyType, void*) { return false; }
void Addon_RumbleStart(u32, void*) {}
void Addon_RumbleStop(void*) {}
float Addon_MotionQuery(MotionQueryType, void*) { return 0; }
DynamicLibrary* DynamicLibrary_Load(const char*) { return nullptr; }
void DynamicLibrary_Unload(DynamicLibrary*) {}
void* DynamicLibrary_LoadFunction(DynamicLibrary*, const char*) { return nullptr; }
}  // namespace melonDS::Platform

int main(int argc, char** argv) {
	if (argc < 6) return 2;
	FILE *f = fopen(argv[1], "rb"), *patch = fopen(argv[3], "r");
	writes = fopen(argv[4], "wb");
	mix = fopen(argv[5], "wb");
	if (!f || !patch || !writes || !mix) return 2;
	fseek(f, 0, SEEK_END);
	u32 len = (u32)ftell(f);
	rewind(f);
	auto rom = std::make_unique<u8[]>(len);
	if (fread(rom.get(), 1, len, f) != len) return 2;
	unsigned at, byte;
	static char hex[4096];
	while (fscanf(patch, "%x %4095s", &at, hex) == 2)
		for (const char* h = hex; h[0] && h[1] && at < len; h += 2, at++)
			if (sscanf(h, "%2x", &byte) == 1) rom[at] = (u8)byte;

	NDSArgs args;
	args.BitDepth = AudioBitDepth::_16Bit;
	auto cart = NDSCart::ParseROM(std::move(rom), len, nullptr);
	if (!cart) return 3;
	console = new NDS(std::move(args), nullptr);
	console->SetNDSCart(std::move(cart));
	console->Reset();
	console->SetupDirectBoot("game.nds");
	console->Start();
	console->SPU.SetDegrade10Bit(false);
	spu_told = told;
	spu_asked = asked;
	spu_mixed = mixes;
	const double frame = 560190.0 / 33513982.0;   // seconds
	const std::string keys = argc > 6 ? argv[6] : "3@5,3@8";
	for (long n = 0; n * frame < atof(argv[2]); n++) {
		u32 held = 0;
		for (const char* k = keys.c_str(); k; k = strchr(k, ',') ? strchr(k, ',') + 1 : nullptr) {
			unsigned key;
			double at;
			if (sscanf(k, "%u@%lf", &key, &at) == 2 && n * frame >= at && n * frame < at + 4 * frame) held |= 1u << key;
		}
		console->SetKeyMask(0xFFF & ~held);
		console->RunFrame();
		static s16 drop[2048];
		while (console->SPU.ReadOutput(drop, 1024) > 0) {}
	}
	fclose(writes);
	fclose(mix);
	fflush(nullptr);
	_Exit(0);
}
