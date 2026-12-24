package io.github.saschb2b.cyberworldendless;

import android.content.Context;
import android.content.Intent;
import android.content.SharedPreferences;
import android.content.UriPermission;
import android.database.Cursor;
import android.net.Uri;
import android.provider.DocumentsContract;
import android.provider.DocumentsContract.Document;
import android.provider.OpenableColumns;
import android.util.Log;

import java.io.File;
import java.io.FileInputStream;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.util.ArrayList;
import java.util.HashSet;
import java.util.List;
import java.util.Locale;
import java.util.Set;

/**
 * The ROMs from the folder the player chose in the launcher (src/launcher/),
 * or the files picked there. Each ROM is told by its header's game code;
 * the three games' USA and Japanese editions are checked by their
 * SHA-1 and those alone copied into the app's own ROM folder, where the
 * game reads them; every other ROM is named with why it was refused. The folder is kept (its access persisted, read
 * and write) and looked in again at each start, so BN5 put there later comes
 * in by itself; the saves' copy the game keeps in it (cyberworld-endless.cwsave,
 * src/launcher/mirror.h) is read and written here. Nothing leaves the device.
 */
final class RomLook {
    static final String TAG = "Cyberworld";
    static final long ROM_SIZE = 8L * 1024 * 1024;
    /** The saves' copy in the folder: backup.h's BACKUP_NAME (a nightly's
     *  its own, src/core/channel.h). */
    static final String SAVES = BuildConfig.NIGHTLY ? "cyberworld-endless-nightly.cwsave" : "cyberworld-endless.cwsave";
    static final long SAVES_MAX = 16L << 20;

    /** The games taken, in rom.h's slots (bit 1 << slot each, the
     *  launcher's cartridges' bits) */
    static final int BN6 = 0, BN5 = 1, BN4 = 2, SLOTS = 3;
    static final long DS_SIZE = 32L * 1024 * 1024;

    /** A ROM the game takes: its game's slot, its header's game code, its
     *  SHA-1, its copy's name and its name in a note. */
    static final class Rom {
        final int slot;
        final String code, sha1, file, tag;
        Rom(int slot, String code, String sha1, String file, String tag) {
            this.slot = slot; this.code = code; this.sha1 = sha1; this.file = file; this.tag = tag;
        }
        long size() { return file.endsWith(".nds") ? DS_SIZE : ROM_SIZE; }
        String changed() { return tag + ", but changed: patched, trimmed or a bad dump"; }
    }
    /** Every edition of each, a Japanese cartridge's copy named as the USA
     *  one's (src/launcher/launcher_roms.c): one copy fills the slot. */
    static final Rom[] ROMS = {
        new Rom(BN6, "BR5E", "89fe0bac4fd3d2ab1d2ca35e87ef8b1294a84cd6", "bn6g.gba", "BN6 Cybeast Gregar (USA)"),
        new Rom(BN6, "BR5J", "48472efa4657db47cd3b6d146d9fe9fe730c4439", "bn6g.gba", "BN6 Gregar (Japan)"),
        new Rom(BN5, "A5TE", "251ac54ed93e680a64b2fc51f2b806d6b768acfc", "bn5ds.nds", "BN5 Double Team DS (USA)"),
        new Rom(BN5, "A5TJ", "91c0e8cbab2b1887e73f9f0275514965f51f29b8", "bn5ds.nds", "BN5 Twin Leaders DS (Japan)"),
        new Rom(BN4, "B4WE", "a97e96a7da03abd70f7953328e511b9fa29179f1", "bn4rs.gba", "BN4 Red Sun (USA)"),
        new Rom(BN4, "B4WJ", "7efe1b77c39b58e1400af5392bec313003fa7861", "bn4rs.gba", "BN4 Red Sun (Japan)"),
        new Rom(BN4, "B4BE", "5e017c803ddc768efb8010314b46bc17e9757f71", "bn4bm.gba", "BN4 Blue Moon (USA)"),
        new Rom(BN4, "B4BJ", "c4302ada1ff652c740dff51df6dec801fd5b7854", "bn4bm.gba", "BN4 Blue Moon (Japan)"),
    };
    /** BN5's GBA version, whichever of OTHERS' it is: kept for its music
     *  alone (src/audio/bn5_gba.h), so no SHA-1 is asked of it. */
    static final Rom BN5_GBA = new Rom(BN5, null, null, "bn5c.gba", "BN5's GBA version");
    /** The other versions by header code, as in src/core/rom.c. */
    static final String[][] OTHERS = {
        { "BR6E", "BN6 Cybeast Falzar, not Gregar" },
        { "BR6P", "BN6 Cybeast Falzar (Europe), not Gregar" },
        { "BR6J", "Rockman EXE 6 Falzar (Japan), not Gregar" },
        { "BR5P", "BN6 Cybeast Gregar (Europe), not the USA or Japanese version" },
        { "BRKE", "BN5 Team Colonel is a GBA game. Use Double Team DS (USA)" },
        { "BRBE", "BN5 Team ProtoMan is a GBA game. Use Double Team DS (USA)" },
        { "BRKP", "BN5 Team Colonel (Europe) is a GBA game. Use Double Team DS (USA)" },
        { "BRKJ", "BN5 Team of Colonel (Japan) is a GBA game. Use Twin Leaders DS (Japan)" },
        { "BRBP", "BN5 Team ProtoMan (Europe) is a GBA game. Use Double Team DS (USA)" },
        { "BRBJ", "BN5 Team of Blues (Japan) is a GBA game. Use Twin Leaders DS (Japan)" },
    };
    static final String OTHER_GAME = "not BN6 Gregar, BN5 Double Team DS or BN4 Red Sun or Blue Moon";
    static final String BN6_NAMED = "BN6 Cybeast Gregar (USA or Japan)";

    /** The edition whose game code is at 0x0C (a DS cartridge) or 0xAC (a
     *  GBA one) of the header `head`; null for none */
    static Rom edition(byte[] head) {
        for (Rom r : ROMS)
            if (r.code.equals(new String(head, r.slot == BN5 ? 0x0C : 0xAC, 4, StandardCharsets.US_ASCII))) return r;
        return null;
    }

    /** `names` as a list read aloud: "A", "A or B", "A, B or C" (`last` the word before the last) */
    static String listed(List<String> names, String last) {
        StringBuilder s = new StringBuilder();
        for (int i = 0; i < names.size(); ++i)
            s.append(i == 0 ? "" : i == names.size() - 1 ? " " + last + " " : ", ").append(names.get(i));
        return s.toString();
    }

    /** The games in `bits`, "BN5 and BN4", `bn6` BN6's name */
    static String tags(int bits, String bn6) {
        List<String> names = new ArrayList<>();
        for (int i = 0; i < SLOTS; ++i) if ((bits & 1 << i) != 0) names.add(i == BN4 ? "BN4" : i == BN5 ? "BN5" : bn6);
        return listed(names, "and");
    }

    /** Whether every ROM taken has its copy kept */
    static boolean allKept(Context c) {
        for (int i = 0; i < SLOTS; ++i) if (!kept(c, i)) return false;
        return true;
    }
    static final String[] COLUMNS = {
        Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME, Document.COLUMN_MIME_TYPE, Document.COLUMN_SIZE, Document.COLUMN_LAST_MODIFIED,
    };

    static File romDir(Context c) { return new File(c.getFilesDir(), "rom"); }
    static File dataDir(Context c) { return new File(c.getFilesDir(), "data"); }
    static boolean kept(Context c, int slot) {
        for (Rom r : ROMS) if (r.slot == slot && new File(romDir(c), r.file).length() == r.size()) return true;
        return false;
    }

    private final Context ctx;
    private final SharedPreferences prefs;
    private final SharedPreferences savesPrefs;

    RomLook(Context ctx) {
        this.ctx = ctx;
        prefs = ctx.getSharedPreferences("roms", Context.MODE_PRIVATE);
        savesPrefs = ctx.getSharedPreferences("saves", Context.MODE_PRIVATE);
    }

    // ---- the folder kept ----

    Uri folder() {
        String s = prefs.getString("folder", null);
        return s == null ? null : Uri.parse(s);
    }

    String folderName() { return prefs.getString("folderName", "your ROM folder"); }

    Uri savesFolder() {
        String s = savesPrefs.getString("folder", null);
        return s == null ? folder() : Uri.parse(s);
    }

    String savesFolderName() {
        return savesPrefs.contains("folder") ? savesPrefs.getString("folderName", "your transfer folder") : folderName();
    }

    boolean keepSavesFolder(Uri tree, String name, int flags) {
        int keep = flags & (Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
        try {
            ctx.getContentResolver().takePersistableUriPermission(tree, keep != 0 ? keep : Intent.FLAG_GRANT_READ_URI_PERMISSION);
        } catch (SecurityException e) { return false; }
        String previous = savesPrefs.getString("folder", null);
        Uri old = previous == null ? null : Uri.parse(previous);
        if (old != null && !old.equals(tree) && !old.equals(folder())) release(old);
        savesPrefs.edit().putString("folder", tree.toString()).putString("folderName", name).apply();
        return true;
    }

    private void release(Uri tree) {
        try {
            ctx.getContentResolver().releasePersistableUriPermission(tree,
                Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
        } catch (SecurityException e) { /* (gone already, or held read-only) */ }
    }

    /** The grant kept for the looks at later starts and the saves' copy:
     *  read, and write where the picker gave it (one held before for another
     *  folder is given back). */
    void keepFolder(Uri tree, String name, int flags) {
        Uri old = folder();
        int keep = flags & (Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
        try {
            ctx.getContentResolver().takePersistableUriPermission(tree, keep != 0 ? keep : Intent.FLAG_GRANT_READ_URI_PERMISSION);
        } catch (SecurityException e) {
            /* (a provider whose grants can't be kept: this look only) */
            Log.w(TAG, "the folder's access could not be kept: " + e.getMessage());
            return;
        }
        String saveTree = savesPrefs.getString("folder", null);
        if (old != null && !old.equals(tree) && !old.toString().equals(saveTree)) release(old);
        prefs.edit().putString("folder", tree.toString()).putString("folderName", name).apply();
    }

    String nameOf(Uri tree) {
        try (Cursor c = ctx.getContentResolver().query(DocumentsContract.buildDocumentUriUsingTree(tree, DocumentsContract.getTreeDocumentId(tree)),
                new String[] { Document.COLUMN_DISPLAY_NAME }, null, null, null)) {
            if (c != null && c.moveToFirst() && !c.isNull(0)) return c.getString(0);
        } catch (Exception e) { /* (named generically) */ }
        return "your ROM folder";
    }

    private boolean granted(Uri tree, boolean write) {
        for (UriPermission p : ctx.getContentResolver().getPersistedUriPermissions())
            if (p.getUri().equals(tree) && p.isReadPermission() && (!write || p.isWritePermission())) return true;
        return false;
    }

    // ---- looking ----

    /** What one look found: the ROMs it copied in, and each file it refused, with why. */
    static final class Look {
        String where;                                   // the folder's name; null for files picked
        String lost;                                    // the folder could not be opened: why
        int files, roms, battleNetwork;                 // files picked; .gba and .nds looked at; Battle Network ROMs refused
        final Rom[] kept = new Rom[SLOTS];              // copied in now
        boolean music;                                  // BN5's GBA version kept, for its music
        final List<String> refused = new ArrayList<>();    // "name: why", Battle Network ROMs first
        final List<String> zipped = new ArrayList<>();

        void refuse(String name, String why, boolean bn) {
            if (bn) refused.add(battleNetwork++, name + ": " + why);
            else refused.add(name + ": " + why);
        }
        int bits() {
            int b = 0;
            for (int i = 0; i < kept.length; ++i) if (kept[i] != null) b |= 1 << i;
            return b;
        }
    }

    /**
     * A look at the folder (tree, called where): its .gba and .nds files and
     * those of the folders directly in it. A look no player asked for (a start's) is
     * quick: only a cartridge of a supported size not settled before (its document, size and
     * date) is opened. The saves' copy is the game's to read (savesGet).
     */
    Look lookFolder(Uri tree, String where, boolean pick) {
        Look l = new Look();
        l.where = where;
        Set<String> seen = new HashSet<>(prefs.getStringSet("seen", new HashSet<>()));
        int before = seen.size();
        try {
            if (!pick && !granted(tree, false)) throw new SecurityException("its access is no longer held");
            walk(tree, DocumentsContract.getTreeDocumentId(tree), 1, !pick, seen, l);
        } catch (Exception e) {
            l.lost = e.getClass().getSimpleName() + ": " + e.getMessage();
        }
        if (seen.size() != before) {
            if (seen.size() > 400) seen.clear();
            prefs.edit().putStringSet("seen", seen).apply();
        }
        Log.i(TAG, "looked in " + where + ": " + l.roms + " ROMs" + (l.bits() != 0 ? ", kept " + l.bits() : "")
            + (l.refused.isEmpty() ? "" : ", refused " + l.refused)
            + (l.lost != null ? ", could not open it (" + l.lost + ")" : ""));
        return l;
    }

    /** The files picked: whatever their names, each is looked at (the player
     *  chose it), BN5's GBA version after the DS ROM it may have come with. */
    Look lookFiles(List<Uri> files) {
        Look l = new Look();
        l.files = files.size();
        List<Uri> last = new ArrayList<>();
        byte[] head = new byte[0xB0];
        for (Uri u : files) {
            if (readHead(u, head) == head.length && bn5Gba(head)) last.add(u);
            else lookFile(u, l);
        }
        for (Uri u : last) lookFile(u, l);
        Log.i(TAG, "looked at " + l.files + " files picked: kept " + l.bits() + (l.music ? " and BN5's music" : "") + (l.refused.isEmpty() ? "" : ", refused " + l.refused));
        return l;
    }

    private void lookFile(Uri u, Look l) {
        String name = "a file";
        long size = -1;
        try (Cursor c = ctx.getContentResolver().query(u, new String[] { OpenableColumns.DISPLAY_NAME, OpenableColumns.SIZE }, null, null, null)) {
            if (c != null && c.moveToFirst()) {
                if (!c.isNull(0)) name = c.getString(0);
                if (!c.isNull(1)) size = c.getLong(1);
            }
        } catch (Exception e) { /* (named generically) */ }
        if (zipped(name, l)) return;
        ++l.roms;
        offer(u, name, size, l);
    }

    private void walk(Uri tree, String doc, int depth, boolean quick, Set<String> seen, Look l) throws FileNotFoundException {
        List<String> dirs = new ArrayList<>();
        try (Cursor c = ctx.getContentResolver().query(DocumentsContract.buildChildDocumentsUriUsingTree(tree, doc), COLUMNS, null, null, null)) {
            if (c == null) throw new FileNotFoundException("its files could not be listed");
            while (c.moveToNext()) {
                String id = c.getString(0), name = c.getString(1);
                if (Document.MIME_TYPE_DIR.equals(c.getString(2))) {
                    if (depth > 0) dirs.add(id);
                    continue;
                }
                if (name == null || zipped(name, l) || (!name.toLowerCase(Locale.ROOT).endsWith(".gba") && !name.toLowerCase(Locale.ROOT).endsWith(".nds"))) continue;
                long size = c.isNull(3) ? -1 : c.getLong(3), date = c.isNull(4) ? 0 : c.getLong(4);
                String key = id + "|" + size + "|" + date;
                ++l.roms;
                if (quick && ((size != ROM_SIZE && size != DS_SIZE) || seen.contains(key))) continue;
                if (offer(DocumentsContract.buildDocumentUriUsingTree(tree, id), name, size, l)) seen.add(key);
            }
        }
        for (String d : dirs) walk(tree, d, depth - 1, quick, seen, l);
    }

    private static boolean zipped(String name, Look l) {
        String n = name.toLowerCase(Locale.ROOT);
        if (!n.endsWith(".zip") && !n.endsWith(".7z") && !n.endsWith(".rar")) return false;
        l.zipped.add(name);
        return true;
    }

    /**
     * One file: told by its header's game code; BN6's or another game's
     * taken checked by its SHA-1 and copied in. True when it is settled (taken, refused, or
     * the same as a copy kept), so a quick look need not open it again;
     * false when it could not be read this time.
     */
    private boolean offer(Uri uri, String name, long size, Look l) {
        byte[] head = new byte[0xB0];
        int got = readHead(uri, head);
        if (got < 0) { l.refuse(name, "could not be read", false); return false; }
        if (got < head.length) { l.refuse(name, "not a GBA or DS ROM", false); return true; }
        Rom edition = edition(head);
        if (edition != null) {
            if (kept(ctx, edition.slot)) return true;
            String why = size >= 0 && size != edition.size() ? edition.changed() : copy(uri, edition);
            if (why == null) l.kept[edition.slot] = edition;
            else l.refuse(name, why, true);
            return true;
        }
        if (l.files > 0 && bn5Gba(head) && kept(ctx, BN5)) {
            /* (picked beside BN5's DS ROM: the game takes its music from the copy, and tells of it) */
            String why = size >= 0 && size != BN5_GBA.size() ? BN5_GBA.changed() : copy(uri, BN5_GBA);
            if (why == null) l.music = true;
            else l.refuse(name, why, true);
            return true;
        }
        String code = gbaCode(head);
        for (String[] o : OTHERS) {
            if (!o[0].equals(code)) continue;
            l.refuse(name, o[1], true);
            return true;
        }
        l.refuse(name, OTHER_GAME, false);
        return true;
    }

    private static String gbaCode(byte[] head) { return new String(head, 0xAC, 4, StandardCharsets.US_ASCII); }

    /** Whether a header is BN5's GBA version's: Team Colonel's or Team ProtoMan's */
    private static boolean bn5Gba(byte[] head) { return gbaCode(head).startsWith("BRK") || gbaCode(head).startsWith("BRB"); }

    private int readHead(Uri uri, byte[] head) {
        try (InputStream in = ctx.getContentResolver().openInputStream(uri)) {
            if (in == null) return -1;
            int n = 0;
            for (int k; n < head.length && (k = in.read(head, n, head.length - n)) > 0; ) n += k;
            return n;
        } catch (Exception e) {
            return -1;
        }
    }

    /** Copies the ROM `edition` in from uri, its SHA-1 (where it has one) checked on the way; null when it is that ROM, unchanged. */
    private String copy(Uri uri, Rom edition) {
        File dir = romDir(ctx), part = new File(dir, edition.file + ".part");
        if (!dir.isDirectory() && !dir.mkdirs()) return "the app could not make its ROM folder";
        try (InputStream in = ctx.getContentResolver().openInputStream(uri); OutputStream out = new FileOutputStream(part)) {
            if (in == null) return "could not be read";
            MessageDigest sha1 = MessageDigest.getInstance("SHA-1");
            byte[] buf = new byte[1 << 16];
            long n = 0;
            for (int k; (k = in.read(buf)) > 0; ) {
                out.write(buf, 0, k);
                sha1.update(buf, 0, k);
                n += k;
                if (n > edition.size()) break;
            }
            StringBuilder hex = new StringBuilder();
            for (byte b : sha1.digest()) hex.append(String.format("%02x", b));
            if (n != edition.size() || (edition.sha1 != null && !edition.sha1.equals(hex.toString()))) {
                part.delete();
                return edition.changed();
            }
        } catch (Exception e) {
            part.delete();
            return "could not be read: " + e.getMessage();
        }
        if (!part.renameTo(new File(dir, edition.file))) {
            part.delete();
            return "the app could not keep it";
        }
        return null;
    }

    // ---- what a look says ----

    /** The launcher's note on a look: what came in, else why nothing did. */
    String words(Look l) {
        if (l.lost != null)
            return "The folder " + (l.where != null ? l.where : folderName()) + " can't be opened any more: it was moved or removed, or its access was taken back. Choose it again.";
        StringBuilder s = new StringBuilder();
        if (l.bits() != 0) {
            s.append("Took ").append(tags(l.bits(), l.kept[BN6] != null ? l.kept[BN6].tag : "")).append(l.where != null ? " from " + l.where : "").append('.');
        } else if (kept(ctx, BN6)) {
            int missing = 0;
            for (int i = 1; i < SLOTS; ++i) if (!kept(ctx, i)) missing |= 1 << i;
            if (missing == 0) s.append("All the ROMs are in already.");
            else s.append("No ").append(tags(missing, "").replace(" and ", " or ")).append(l.where != null ? " in " + l.where : " there").append('.');
        } else if (l.where != null) {
            s.append(l.roms == 0 ? "No .gba or .nds file in " + l.where + " or the folders in it." : "No " + BN6_NAMED + " in " + l.where + ".");
        } else s.append(l.files == 1 ? "That is not " : "None of those is ").append(BN6_NAMED).append('.');
        int shown = 0;
        for (String r : l.refused) {
            if (shown == 3) break;
            s.append(' ').append(r).append('.');
            ++shown;
        }
        if (l.refused.size() > shown) s.append(" And ").append(l.refused.size() - shown).append(" more.");
        for (int k = 0; k < l.zipped.size() && k < 2; ++k) s.append(' ').append(l.zipped.get(k)).append(" is zipped: unzip it first.");
        return s.toString();
    }

    // ---- the saves' copy in the folder (src/launcher/mirror.h) ----

    /** The first of `names` the folder holds, in that order; null where it
     *  was listed and holds none. A folder that cannot be listed throws, so
     *  a failing provider is never taken for a file that is not there. */
    private Uri child(Uri tree, String... names) throws FileNotFoundException {
        String doc = DocumentsContract.getTreeDocumentId(tree);
        Uri[] found = new Uri[names.length];
        try (Cursor c = ctx.getContentResolver().query(DocumentsContract.buildChildDocumentsUriUsingTree(tree, doc),
                new String[] { Document.COLUMN_DOCUMENT_ID, Document.COLUMN_DISPLAY_NAME }, null, null, null)) {
            if (c == null) throw new FileNotFoundException("the folder's files could not be listed");
            while (c.moveToNext())
                for (int k = 0; k < names.length; ++k)
                    if (found[k] == null && names[k].equals(c.getString(1))) found[k] = DocumentsContract.buildDocumentUriUsingTree(tree, c.getString(0));
        }
        for (Uri u : found) if (u != null) return u;
        return null;
    }

    /** The saves folder's SAVES (or SAVES.new, where a write was cut short
     *  before its rename) copied whole to `to`: 1 copied; 0 where there is
     *  none, no folder kept or its access gone, or it cannot be listed (a
     *  write there would fail too); -1 where it is there but cannot be
     *  read. Nothing is left at `to` but a whole copy. */
    int getSaves(File to) {
        Uri tree = savesFolder(), saves;
        try {
            saves = tree != null && granted(tree, false) ? child(tree, SAVES, SAVES + ".new") : null;
        } catch (Exception e) {
            Log.w(TAG, "saves: " + savesFolderName() + " could not be listed: " + e.getMessage());
            saves = null;
        }
        if (saves == null) {
            to.delete();
            new File(to.getPath() + ".part").delete();
            return 0;
        }
        return copySaves(saves, to) ? 1 : -1;
    }

    /** The file at `from` copied whole to `to`, by way of a .part: bytes
     *  only, as the game checks and compares them on every system. False
     *  where it cannot be read, is empty or past SAVES_MAX; nothing is left
     *  at `to` then. */
    boolean copySaves(Uri from, File to) {
        File part = new File(to.getPath() + ".part"), dir = to.getParentFile();
        if (dir != null) dir.mkdirs();
        long n = 0;
        try (InputStream in = ctx.getContentResolver().openInputStream(from); OutputStream out = new FileOutputStream(part)) {
            if (in == null) n = -1;
            byte[] buf = new byte[1 << 16];
            for (int k; n >= 0 && n <= SAVES_MAX && (k = in.read(buf)) > 0; n += k) out.write(buf, 0, k);
        } catch (Exception e) {
            Log.w(TAG, "saves: " + SAVES + " could not be read: " + e.getMessage());
            n = -1;
        }
        if (n > 0 && n <= SAVES_MAX && part.renameTo(to)) return true;
        part.delete();
        to.delete();
        return false;
    }

    String fileName(Uri uri) {
        try (Cursor c = ctx.getContentResolver().query(uri, new String[] { OpenableColumns.DISPLAY_NAME }, null, null, null)) {
            if (c != null && c.moveToFirst() && !c.isNull(0)) return c.getString(0);
        } catch (Exception e) { /* (named generically) */ }
        return SAVES;
    }

    /** The saves' file `from` written into the folder kept as SAVES: a new
     *  one written whole, then put in the old one's place; where the folder's
     *  provider renames nothing, written over the old one. False where no
     *  folder is kept, its access is read-only, or it fails. */
    boolean putSaves(File from) {
        Uri tree = savesFolder();
        if (tree == null || !granted(tree, true) || !from.isFile()) return false;
        try {
            Uri parent = DocumentsContract.buildDocumentUriUsingTree(tree, DocumentsContract.getTreeDocumentId(tree));
            Uri old = child(tree, SAVES), stale = child(tree, SAVES + ".new");
            if (stale != null) DocumentsContract.deleteDocument(ctx.getContentResolver(), stale);
            Uri fresh = DocumentsContract.createDocument(ctx.getContentResolver(), parent, "application/octet-stream", SAVES + ".new");
            if (fresh == null || !write(from, fresh)) return false;
            if (!renames(fresh)) {
                DocumentsContract.deleteDocument(ctx.getContentResolver(), fresh);
                Uri into = old != null ? old : DocumentsContract.createDocument(ctx.getContentResolver(), parent, "application/octet-stream", SAVES);
                return into != null && write(from, into);
            }
            if (old != null) DocumentsContract.deleteDocument(ctx.getContentResolver(), old);
            return DocumentsContract.renameDocument(ctx.getContentResolver(), fresh, SAVES) != null;
        } catch (Exception e) {
            Log.w(TAG, "saves: the copy in " + savesFolderName() + " could not be written: " + e.getMessage());
            return false;
        }
    }

    private boolean renames(Uri doc) {
        try (Cursor c = ctx.getContentResolver().query(doc, new String[] { Document.COLUMN_FLAGS }, null, null, null)) {
            return c != null && c.moveToFirst() && (c.getInt(0) & Document.FLAG_SUPPORTS_RENAME) != 0;
        } catch (Exception e) {
            return false;
        }
    }

    /** SAVES' export: the file `from` written into the document the picker
     *  created; where that fails, the document is deleted again, so no empty
     *  or partial file is left behind. */
    boolean export(File from, Uri to) {
        if (from != null && write(from, to)) return true;
        try {
            DocumentsContract.deleteDocument(ctx.getContentResolver(), to);
        } catch (Exception e) {
            Log.w(TAG, "saves: the export's empty file could not be deleted: " + e.getMessage());
        }
        return false;
    }

    boolean write(File from, Uri to) {
        try (InputStream in = new FileInputStream(from); OutputStream out = ctx.getContentResolver().openOutputStream(to, "wt")) {
            if (out == null) return false;
            byte[] buf = new byte[1 << 16];
            for (int k; (k = in.read(buf)) > 0; ) out.write(buf, 0, k);
            return true;
        } catch (Exception e) {
            return false;
        }
    }
}
