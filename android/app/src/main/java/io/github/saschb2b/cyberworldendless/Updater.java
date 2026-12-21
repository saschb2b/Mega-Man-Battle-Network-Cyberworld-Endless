package io.github.saschb2b.cyberworldendless;

import android.util.Log;

import java.io.ByteArrayOutputStream;
import java.io.InputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/** Fetches only the release notes and version. The browser handles downloads. */
final class Updater {
    private static final String TAG = "Cyberworld";
    private static final int LOOK_MAX = 64 * 1024;   // (update.json with its changes: src/update/update.c's MANIFEST_MAX)

    private final ExecutorService work = Executors.newSingleThreadExecutor();
    private volatile String looked;
    private volatile boolean stop;

    /** update.json fetched from `url`: false where it was not begun. */
    boolean look(String url, String agent) {
        looked = null;
        stop = false;
        work.execute(() -> {
            String text = get(url, agent);
            looked = text != null ? "1\n" + text : "0\n";
        });
        return true;
    }

    /** The look's answer once, null while it is under way. */
    String looked() {
        String r = looked;
        if (r != null) looked = null;
        return r;
    }

    void stop() { stop = true; }

    void close() {
        stop();
        work.shutdownNow();
    }

    private static HttpURLConnection open(String url, String agent) throws Exception {
        HttpURLConnection c = (HttpURLConnection) new URL(url).openConnection();
        c.setConnectTimeout(10000);
        c.setReadTimeout(30000);
        c.setUseCaches(false);
        c.setRequestProperty("User-Agent", agent);
        return c;
    }

    /** A short text file, null where none came */
    private String get(String url, String agent) {
        HttpURLConnection c = null;
        try {
            c = open(url, agent);
            if (c.getResponseCode() != 200) return null;
            ByteArrayOutputStream text = new ByteArrayOutputStream();
            byte[] b = new byte[4096];
            try (InputStream in = c.getInputStream()) {
                for (int n; (n = in.read(b)) > 0; ) {
                    if (stop || text.size() + n >= LOOK_MAX) return null;
                    text.write(b, 0, n);
                }
            }
            return new String(text.toByteArray(), StandardCharsets.UTF_8);
        } catch (Exception e) {
            Log.i(TAG, "update: no update.json (" + e + ")");
            return null;
        } finally {
            if (c != null) c.disconnect();
        }
    }
}
