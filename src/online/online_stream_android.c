#include "online_stream.h"

#ifdef __ANDROID__
#include <jni.h>

/* each link's OnlineStream (OnlineLink, online_socket.h): a global
 * reference its worker alone uses and drops. One shared by the Square's
 * link and the relay's was replaced and deleted under the Square's
 * worker by a cloud push, and Android closed the game (issue #1045). */
static jobject stream[ONLINE_LINKS];
/* (OnlineStream's methods: the same for every link, found once) */
static jmethodID open_stream, status, send_bytes, receive_bytes, random_bytes, close_stream;
static SDL_SpinLock methods_lock;

static bool java_ok(JNIEnv *env) {
	if (!(*env)->ExceptionCheck(env)) return true;
	(*env)->ExceptionClear(env);
	return false;
}

/* OnlineStream's methods, from the first stream made */
static bool find_methods(JNIEnv *env, jobject local) {
	SDL_AtomicLock(&methods_lock);
	if (!close_stream) {
		jclass type = (*env)->GetObjectClass(env, local);
		open_stream = (*env)->GetMethodID(env, type, "open", "(Ljava/lang/String;)V");
		status = (*env)->GetMethodID(env, type, "status", "()I");
		send_bytes = (*env)->GetMethodID(env, type, "send", "([B)Z");
		receive_bytes = (*env)->GetMethodID(env, type, "receive", "(I)[B");
		random_bytes = (*env)->GetMethodID(env, type, "random", "(I)[B");
		jmethodID close = (*env)->GetMethodID(env, type, "close", "()V");
		(*env)->DeleteLocalRef(env, type);
		/* (set last: the others are there once it is) */
		if (java_ok(env) && open_stream && status && send_bytes && receive_bytes && random_bytes) close_stream = close;
	}
	SDL_AtomicUnlock(&methods_lock);
	return close_stream != NULL;
}

static bool create_stream(JNIEnv *env, OnlineLink link) {
	jobject activity = SDL_AndroidGetActivity();
	if (!activity) return false;
	jclass activity_class = (*env)->GetObjectClass(env, activity);
	jmethodID create = (*env)->GetMethodID(env, activity_class, "onlineStream", "()Lio/github/saschb2b/cyberworldendless/OnlineStream;");
	jobject local = create ? (*env)->CallObjectMethod(env, activity, create) : NULL;
	(*env)->DeleteLocalRef(env, activity_class);
	(*env)->DeleteLocalRef(env, activity);
	if (!java_ok(env) || !local) return false;
	bool found = find_methods(env, local);
	stream[link] = found ? (*env)->NewGlobalRef(env, local) : NULL;
	(*env)->DeleteLocalRef(env, local);
	return java_ok(env) && stream[link];
}

bool online_stream_open(OnlineLink link, const char *url, SDL_atomic_t *stop, char *error, size_t size) {
	JNIEnv *env = SDL_AndroidGetJNIEnv();
	/* (one left open by a try that failed: closed first) */
	online_stream_close(link);
	if (!env || !create_stream(env, link)) { SDL_strlcpy(error, "Could not open Android networking", size); return false; }
	jstring address = (*env)->NewStringUTF(env, url);
	if (!address) return false;
	(*env)->CallVoidMethod(env, stream[link], open_stream, address);
	(*env)->DeleteLocalRef(env, address);
	uint32_t started = SDL_GetTicks();
	while (java_ok(env) && !SDL_AtomicGet(stop) && SDL_GetTicks() - started < 7000) {
		int state = (*env)->CallIntMethod(env, stream[link], status);
		if (!java_ok(env) || state < 0) break;
		if (state == 1) return true;
		SDL_Delay(10);
	}
	SDL_strlcpy(error, "Connection failed or timed out", size);
	return false;
}

bool online_stream_send(OnlineLink link, const uint8_t *data, size_t size) {
	JNIEnv *env = SDL_AndroidGetJNIEnv();
	if (!env || !stream[link] || size > 2048) return false;
	jbyteArray bytes = (*env)->NewByteArray(env, (jsize)size);
	if (!bytes) { java_ok(env); return false; }
	(*env)->SetByteArrayRegion(env, bytes, 0, (jsize)size, (const jbyte *)data);
	bool ok = java_ok(env) && (*env)->CallBooleanMethod(env, stream[link], send_bytes, bytes) != JNI_FALSE;
	(*env)->DeleteLocalRef(env, bytes);
	return java_ok(env) && ok;
}

static int read_bytes(OnlineLink link, uint8_t *data, size_t size, jmethodID method) {
	JNIEnv *env = SDL_AndroidGetJNIEnv();
	if (!env || !stream[link]) return -1;
	/* A stream may return fewer bytes than the caller's buffer holds. */
	if (size > 2048) size = 2048;
	jbyteArray bytes = (*env)->CallObjectMethod(env, stream[link], method, (jint)size);
	if (!java_ok(env) || !bytes) return -1;
	jsize count = (*env)->GetArrayLength(env, bytes);
	if (count >= 0 && (size_t)count <= size) (*env)->GetByteArrayRegion(env, bytes, 0, count, (jbyte *)data);
	else count = -1;
	(*env)->DeleteLocalRef(env, bytes);
	return java_ok(env) ? count : -1;
}

int online_stream_receive(OnlineLink link, uint8_t *data, size_t size) { return read_bytes(link, data, size, receive_bytes); }
bool online_stream_random(OnlineLink link, uint8_t *out, size_t size) { return read_bytes(link, out, size, random_bytes) == (int)size; }

void online_stream_close(OnlineLink link) {
	JNIEnv *env = SDL_AndroidGetJNIEnv();
	if (!env || !stream[link]) return;
	(*env)->CallVoidMethod(env, stream[link], close_stream);
	java_ok(env);
	(*env)->DeleteGlobalRef(env, stream[link]);
	stream[link] = NULL;
}
/* (the stream is not one the worker can wait on here: looked at every
 * millisecond, a key sent at the next look; online_socket.h) */
void online_stream_wait(OnlineLink link, uint32_t ms) { (void)link; SDL_Delay(ms ? 1 : 0); }
void online_stream_wake(OnlineLink link) { (void)link; }
#endif
