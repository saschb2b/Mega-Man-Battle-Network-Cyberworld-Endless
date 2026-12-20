package io.github.saschb2b.cyberworldendless;

import android.content.ActivityNotFoundException;
import android.content.ClipData;
import android.content.Intent;
import android.content.res.Configuration;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.provider.DocumentsContract;
import android.system.ErrnoException;
import android.system.Os;
import android.view.HapticFeedbackConstants;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.WindowManager;
import android.widget.Toast;

import java.io.File;
import java.io.InputStream;
import java.io.OutputStream;
import java.net.HttpURLConnection;
import java.net.URL;
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.List;
import java.util.concurrent.ArrayBlockingQueue;
import java.util.concurrent.ThreadPoolExecutor;
import java.util.concurrent.TimeUnit;

import org.libsdl.app.SDLActivity;

/**
 * The game: SDL's activity running libmain.so, its ROMs in the app's own
 * ROM folder (RomLook). The launcher before the game (src/launcher/) is the
 * game's own screen; it calls in here (src/launcher/pick_android.c) for
 * Android's folder and file pickers, the folder kept looked in again, and
 * the saves' copy written into that folder.
 */
public class GameActivity extends SDLActivity {
    // The local link only. No Wi-Fi scan, location permission or network name.
    public int radioLink() {
        if (Build.VERSION.SDK_INT < 23) return 0;
        android.net.ConnectivityManager cm = (android.net.ConnectivityManager) getSystemService(CONNECTIVITY_SERVICE);
        android.net.Network net = cm.getActiveNetwork();
        if (net == null) return 0;
        android.net.NetworkCapabilities caps = cm.getNetworkCapabilities(net);
        if (caps == null || !caps.hasTransport(android.net.NetworkCapabilities.TRANSPORT_WIFI)) return 0;
        int dbm = Build.VERSION.SDK_INT >= 29 ? caps.getSignalStrength() : 0;
        return dbm > -10 || dbm < -110 ? 2 : dbm <= -75 ? 1 : dbm >= -55 ? 3 : 2;
    }

    /** Called by the game's networking worker through SDL's JNI environment. */
    public OnlineStream onlineStream() { return new OnlineStream(); }

    /** Starts the launcher open (RomActivity's: the icon's ROMs shortcut). */
    static final String EXTRA_LAUNCHER = "launcher";
    static final int PICK_FOLDER = 1, PICK_FILES = 2;
    static final int SAVES_IMPORT = 3, SAVES_EXPORT = 4, SAVES_FOLDER = 5;

    /* the layer's map on a display beside this one, where there is one */
    private SecondScreen second;
    private RomLook roms;
    /* a picker's end, for romsResult: "status\nsaves\nwords" */
    private volatile String picked;
    private volatile boolean picking;
    /* SAVES' picker: its end for savesResult ("status\ntext"), its kind
     * while it is open (-1 none) and an export's file */
    private volatile String savesPicked;
    private volatile int savesKind = -1;
    private File savesExport;

    @Override
    protected void onCreate(Bundle state) {
        updateDeveloper();
        super.onCreate(state);
        getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);
        if (!mBrokenLibraries) second = SecondScreen.open(this);
        /* (the activity made again while SAVES' picker was open: its answer
         * still comes here, and an export still has its file to write) */
        if (state != null && state.getInt("savesKind", -1) >= 0) {
            savesKind = state.getInt("savesKind");
            String from = state.getString("savesExport");
            savesExport = from == null ? null : new File(from);
            picking = true;
        }
    }

    @Override
    protected void onSaveInstanceState(Bundle state) {
        super.onSaveInstanceState(state);
        if (savesKind < 0) return;
        state.putInt("savesKind", savesKind);
        if (savesExport != null) state.putString("savesExport", savesExport.getPath());
    }

    private RomLook roms() {
        if (roms == null) roms = new RomLook(getApplicationContext());
        return roms;
    }

    /** A left Joy-Con's arrow buttons, sent on as the D-pad's (issue #37).
     *  Linux's hid-nintendo reports them as BTN_DPAD_UP..RIGHT (scan codes
     *  0x220-0x223), which Android's generic key layout (Generic.kl) gives
     *  no key code, so they came as KEYCODE_UNKNOWN and SDL 2's Android
     *  driver dropped them (SDL 3 reads their scan codes instead,
     *  libsdl-org/SDL#15508); the mapping pads.c gives the Joy-Con names
     *  SDL's D-pad buttons. */
    @Override
    public boolean dispatchKeyEvent(KeyEvent event) {
        int dpad = event.getKeyCode() == KeyEvent.KEYCODE_UNKNOWN ? dpadOf(event) : 0;
        if (dpad != 0) {
            event = new KeyEvent(event.getDownTime(), event.getEventTime(), event.getAction(), dpad,
                event.getRepeatCount(), event.getMetaState(), event.getDeviceId(), event.getScanCode(),
                event.getFlags(), event.getSource());
        }
        return super.dispatchKeyEvent(event);
    }

    private static int dpadOf(KeyEvent event) {
        if ((event.getSource() & InputDevice.SOURCE_GAMEPAD) != InputDevice.SOURCE_GAMEPAD
            && (event.getSource() & InputDevice.SOURCE_JOYSTICK) != InputDevice.SOURCE_JOYSTICK) return 0;
        switch (event.getScanCode()) {
        case 0x220: return KeyEvent.KEYCODE_DPAD_UP;
        case 0x221: return KeyEvent.KEYCODE_DPAD_DOWN;
        case 0x222: return KeyEvent.KEYCODE_DPAD_LEFT;
        case 0x223: return KeyEvent.KEYCODE_DPAD_RIGHT;
        default: return 0;
        }
    }

    /** A short tick under the thumb as a touch control is pressed (touch.c
     *  calls it): the view's own key feedback, as Android's keyboard gives,
     *  under the system's touch feedback setting. */
    public void haptic() {
        runOnUiThread(() -> getWindow().getDecorView().performHapticFeedback(HapticFeedbackConstants.VIRTUAL_KEY));
    }

    // ---- the launcher's calls (src/launcher/pick_android.c, the game's thread) ----

    /** SELECT again after saving a battle. The player chooses the recipient. */
    public boolean shareReplay(String path) {
        Intent send = ReplayProvider.share(this, new File(path));
        if (send == null) return false;
        runOnUiThread(() -> {
            if (isFinishing() || isDestroyed()) return;
            try {
                startActivity(Intent.createChooser(send, null));
            } catch (ActivityNotFoundException | SecurityException e) {
                Toast.makeText(this, "Video saved. Could not open sharing.", Toast.LENGTH_SHORT).show();
            }
        });
        return true;
    }

    /** Opens Android's picker: the folder the ROMs are in (0), or the files
     *  themselves, several at once (1). False where one is open already. */
    public boolean romsPick(int kind) {
        if (picking) return false;
        picking = true;
        picked = null;
        runOnUiThread(() -> {
            Intent i;
            if (kind == 1) {
                i = new Intent(Intent.ACTION_OPEN_DOCUMENT);
                i.addCategory(Intent.CATEGORY_OPENABLE);
                i.setType("*/*");
                i.putExtra(Intent.EXTRA_ALLOW_MULTIPLE, true);
            } else {
                i = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
                Uri folder = roms().folder();
                if (Build.VERSION.SDK_INT >= 26 && folder != null) i.putExtra(DocumentsContract.EXTRA_INITIAL_URI, folder);
                i.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION | Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
            }
            try {
                startActivityForResult(i, kind == 1 ? PICK_FILES : PICK_FOLDER);
            } catch (ActivityNotFoundException e) {
                done(0, kind == 1 ? "This device has no file picker." : "No folder picker here. Use ADD FILES.");
            }
        });
        return true;
    }

    /** A picker's end, once: "status\nsaves\nwhat its look found" (status 1
     *  looked, 2 mixed files, 0 cancelled; saves always 0, as the game reads the saves
     *  folder itself: savesGet), null while it is open. */
    public String romsResult() {
        String r = picked;
        if (r != null) picked = null;
        return r;
    }

    /** The other games' ROMs the game offers, by their header's game codes
     *  ("A5TE", "A5TE B4WE"): the looks take those alone beside BN6's
     *  (src/core/rom.c's xrom_offered, told before each pick and look). */
    public boolean romsOffer(String codes) {
        RomLook.offered = codes == null ? "" : codes;
        return true;
    }

    /** The folder kept looked in again (a quick look) for the ROMs the app
     *  lacks: "bits copied in (1 BN6, 2 BN5, 4 BN4)\nwhat it found", "-1\nwhy"
     *  where it cannot be opened, null for no folder kept. */
    public String romsLook() {
        RomLook r = roms();
        Uri folder = r.folder();
        if (folder == null) return null;
        if (RomLook.allKept(this)) return "0\n";
        RomLook.Look l = r.lookFolder(folder, r.folderName(), false);
        if (l.lost != null) return "-1\n" + r.words(l);
        return l.bits() + "\n" + (l.bits() != 0 || !l.refused.isEmpty() ? r.words(l) : "");
    }

    /** The folder kept: its name, null for none. */
    public String romsFolder() {
        return roms().folder() != null ? roms().folderName() : null;
    }

    /** The saves' copy at `from` written into the saves folder (mirror.c). */
    public boolean savesPut(String from) {
        return roms().putSaves(new File(from));
    }

    /** The saves folder's copy read into `to` (RomLook.getSaves): 1 copied,
     *  0 none there to read, -1 there but unreadable. */
    public int savesGet(String to) {
        return roms().getSaves(new File(to));
    }

    /** The saves folder: its name, null for none. */
    public String savesFolder() {
        return roms().savesFolder() == null ? null : roms().savesFolderName();
    }

    /** The saves folder's address, which tells one folder from another. */
    public String savesScope() {
        Uri folder = roms().savesFolder();
        return folder == null ? null : folder.toString();
    }

    /** Opens SAVES' picker: a file to import (0), a new file to export
     *  `from` into (1), or the saves folder (2). False where one is open. */
    public boolean savesPick(int kind, String from) {
        if (picking) return false;
        picking = true;
        savesPicked = null;
        savesExport = from == null ? null : new File(from);
        runOnUiThread(() -> {
            Intent i = new Intent(kind == 2 ? Intent.ACTION_OPEN_DOCUMENT_TREE
                : kind == 1 ? Intent.ACTION_CREATE_DOCUMENT : Intent.ACTION_OPEN_DOCUMENT);
            if (kind != 2) {
                i.addCategory(Intent.CATEGORY_OPENABLE);
                i.setType(kind == 1 ? "application/octet-stream" : "*/*");
                if (kind == 1) i.putExtra(Intent.EXTRA_TITLE, RomLook.SAVES);
            } else {
                i.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION | Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
            }
            Uri folder = roms().savesFolder();
            if (Build.VERSION.SDK_INT >= 26 && folder != null) i.putExtra(DocumentsContract.EXTRA_INITIAL_URI, folder);
            savesKind = kind;
            try {
                startActivityForResult(i, kind == 2 ? SAVES_FOLDER : kind == 1 ? SAVES_EXPORT : SAVES_IMPORT);
            } catch (ActivityNotFoundException e) {
                savesDone(-2, "This device has no file picker.");
            }
        });
        return true;
    }

    /** SAVES' picker's end, once: "status\ntext" (status 1 done, -1 nothing
     *  chosen, -2 failed; the text an import's copy, an export's file name,
     *  the folder's name, or why it failed), null while it is open. */
    public String savesResult() {
        String r = savesPicked;
        if (r != null) savesPicked = null;
        return r;
    }

    private void savesDone(int status, String text) {
        savesKind = -1;
        picking = false;
        savesPicked = status + "\n" + (text == null ? "" : text);
    }

    private void savesEnd(int request, int result, Intent data) {
        /* (the picker is closed: what is left is the copy) */
        savesKind = -1;
        if (result != RESULT_OK || data == null || data.getData() == null) { savesDone(-1, ""); return; }
        Uri uri = data.getData();
        int flags = data.getFlags();
        File from = savesExport;
        new Thread(() -> {
            RomLook r = roms();
            if (request == SAVES_FOLDER) {
                String name = r.nameOf(uri);
                boolean ok = r.keepSavesFolder(uri, name, flags);
                savesDone(ok ? 1 : -2, ok ? name : "The folder could not be kept.");
            } else if (request == SAVES_IMPORT) {
                File to = new File(RomLook.dataDir(this), "saves-import.cwsave");
                boolean ok = r.copySaves(uri, to);
                savesDone(ok ? 1 : -2, ok ? to.getPath() : "The file could not be read.");
            } else {
                boolean ok = r.export(from, uri);
                savesDone(ok ? 1 : -2, ok ? r.fileName(uri) : "The file could not be written.");
            }
        }, "saves-transfer").start();
    }

    /* (romsResult's saves stays 0: the game reads the saves folder itself) */
    private void done(int status, String words) {
        picking = false;
        picked = status + "\n0\n" + (words == null ? "" : words);
    }

    @Override
    protected void onActivityResult(int request, int result, Intent data) {
        super.onActivityResult(request, result, data);
        if (request == SAVES_IMPORT || request == SAVES_EXPORT || request == SAVES_FOLDER) {
            savesEnd(request, result, data);
            return;
        }
        if (request != PICK_FOLDER && request != PICK_FILES) return;
        if (result != RESULT_OK || data == null) {
            done(0, request == PICK_FOLDER && Build.VERSION.SDK_INT >= 30
                ? "No folder chosen. For ROMs in Download, use ADD FILES." : "");
            return;
        }
        RomLook r = roms();
        if (request == PICK_FOLDER && data.getData() != null) {
            Uri tree = data.getData();
            int flags = data.getFlags();
            /* (off the screen's thread: a big folder takes its time) */
            new Thread(() -> {
                String name = r.nameOf(tree);
                r.keepFolder(tree, name, flags);
                RomLook.Look l = r.lookFolder(tree, name, true);
                done(1, r.words(l));
            }).start();
            return;
        }
        List<Uri> files = new ArrayList<>();
        ClipData clip = data.getClipData();
        if (clip != null) for (int k = 0; k < clip.getItemCount(); ++k) files.add(clip.getItemAt(k).getUri());
        else if (data.getData() != null) files.add(data.getData());
        new Thread(() -> {
            RomLook.Look l = r.lookFiles(files);
            if (l.bits() != 0 && !l.refused.isEmpty()) done(2, l.refused.get(0));
            else if (l.bits() != 0 && !l.zipped.isEmpty()) done(2, "Extract the .gba first. " + l.zipped.get(0));
            else done(1, r.words(l));
        }).start();
    }

    // ---- the anonymous statistics (src/analytics/analytics_net.c, the game's thread) ----

    /* one request at a time on a thread of their own, eight waiting at most
     * (more are dropped), none after three failures in a row: each is tried
     * once, never again */
    private final ThreadPoolExecutor stats = new ThreadPoolExecutor(1, 1, 30, TimeUnit.SECONDS,
        new ArrayBlockingQueue<>(8), new ThreadPoolExecutor.DiscardPolicy());
    private volatile int statsFailed;

    /** A payload posted to `url` as JSON, `agent` its User-Agent, off the
     *  game's thread: false where it was dropped. */
    public boolean statsSend(String url, String agent, String body) {
        if (statsFailed >= 3 || stats.getQueue().remainingCapacity() == 0) return false;
        stats.execute(() -> statsFailed = statsPost(url, agent, body) ? 0 : statsFailed + 1);
        return true;
    }

    /** What waits to be sent dropped (the player said no). */
    public void statsDrop() {
        stats.getQueue().clear();
    }

    private static boolean statsPost(String url, String agent, String body) {
        HttpURLConnection c = null;
        try {
            byte[] data = body.getBytes(StandardCharsets.UTF_8);
            c = (HttpURLConnection) new URL(url).openConnection();
            c.setConnectTimeout(5000);
            c.setReadTimeout(10000);
            c.setRequestMethod("POST");
            c.setDoOutput(true);
            c.setUseCaches(false);
            c.setRequestProperty("Content-Type", "application/json");
            c.setRequestProperty("User-Agent", agent);
            c.setFixedLengthStreamingMode(data.length);
            try (OutputStream o = c.getOutputStream()) {
                o.write(data);
            }
            int code = c.getResponseCode();
            /* (its short answer read to its end, so the connection is let go cleanly) */
            try (InputStream in = code < 400 ? c.getInputStream() : c.getErrorStream()) {
                if (in != null) while (in.read() >= 0) { }
            }
            return code >= 200 && code < 300;
        } catch (Exception e) {
            return false;
        } finally {
            if (c != null) c.disconnect();
        }
    }

    // ---- the game's own update (src/update/update_android.c, the game's thread) ----

    private Updater updater;

    private Updater updater() {
        if (updater == null) updater = new Updater(this);
        return updater;
    }

    /** A start's tidying: what an earlier update left. */
    public void updateTidy() { updater().tidy(); }

    /** update.json fetched from `url`, `agent` its User-Agent: false where
     *  it was not begun. */
    public boolean updateLook(String url, String agent) { return updater().look(url, agent); }

    /** The look's answer once: "1\nupdate.json", "0\n" where none came, null
     *  while it is under way. */
    public String updateLooked() { return updater().looked(); }

    /** The APK at `url` downloaded, checked against its size and SHA-256,
     *  and handed to Android's installer. */
    public boolean updateFetch(String url, String agent, long size, String sha256) {
        return updater().fetch(url, agent, size, sha256);
    }

    /** The download's share (0-100), 101 with Android's installer, -1 failed. */
    public int updateProgress() { return updater().progress(); }

    /** The updates switched off: a download under way stops. */
    public void updateStop() { updater().stop(); }

    /* A developer's look elsewhere, as the other systems' environment has
     * it (src/update/update.h): CYBERWORLD_UPDATE_URL and
     * CYBERWORLD_UPDATE_FROM as the intent's extras, which only the app
     * itself and the shell's root can give this activity (not exported) */
    private void updateDeveloper() {
        Intent i = getIntent();
        for (String name : new String[] { "CYBERWORLD_UPDATE_URL", "CYBERWORLD_UPDATE_FROM" }) {
            String v = i == null ? null : i.getStringExtra(name);
            if (v == null) continue;
            try {
                Os.setenv(name, v, true);
            } catch (ErrnoException e) {
                /* (the default kept) */
            }
        }
    }

    // ---- the second screen ----

    /* The second screen comes and goes with the game's own thread, as SDL
     * runs and pauses it: at onStart and onStop from Android 7 on, at
     * onResume and onPause before. (onPause alone also comes with a system
     * dialog over the game, where taking the map down made the lower screen
     * flash: tmc-android, on the Thor.) */
    @Override
    protected void resumeNativeThread() {
        super.resumeNativeThread();
        if (second != null) second.start();
    }

    @Override
    protected void pauseNativeThread() {
        if (second != null) second.stop();
        super.pauseNativeThread();
    }

    /* (the game's window moved to another display, or turned) */
    @Override
    public void onConfigurationChanged(Configuration config) {
        super.onConfigurationChanged(config);
        if (second != null) second.pick();
    }

    /** The second screen's next picture, w x h in its pixels: second_android.c
     *  calls it on the game's thread. */
    public void secondFrame(int w, int h) {
        if (second != null) second.frame(w, h);
    }

    /** ... or the second screen black. */
    public void secondDark() {
        if (second != null) second.dark();
    }

    /* A session ends with its process (the manifest's ":game", apart from
     * RomActivity's): SDL runs the game's C main again in a process Android
     * kept, with the last session's statics, its quit among them, and a game
     * opened again after a quit (or Play after the icon's ROMs shortcut)
     * closed at once. */
    @Override
    protected void onDestroy() {
        if (second != null) second.close();
        if (updater != null) updater.close();
        super.onDestroy();
        if (isFinishing()) System.exit(0);
    }

    @Override
    protected String[] getLibraries() {
        return new String[] { "SDL2", "main" };
    }

    /* (the launcher where it is wanted, or open: the ROMs shortcut) */
    @Override
    protected String[] getArguments() {
        boolean open = getIntent() != null && getIntent().getBooleanExtra(EXTRA_LAUNCHER, false);
        return new String[] { "--rom-dir", RomLook.romDir(this).getPath(), "--data-dir", RomLook.dataDir(this).getPath(),
            "--launcher", open ? "open" : "auto" };
    }
}
