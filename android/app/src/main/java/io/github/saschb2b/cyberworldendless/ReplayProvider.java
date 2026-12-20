package io.github.saschb2b.cyberworldendless;

import android.content.ClipData;
import android.content.ContentProvider;
import android.content.ContentValues;
import android.content.Context;
import android.content.Intent;
import android.database.Cursor;
import android.database.MatrixCursor;
import android.net.Uri;
import android.os.ParcelFileDescriptor;
import android.provider.OpenableColumns;

import java.io.File;
import java.io.FileNotFoundException;

/** A single read-only movie in files/data/replays, never a directory listing. */
public final class ReplayProvider extends ContentProvider {
    private static final String TYPE = "video/quicktime";
    private static final String[] COLUMNS = { OpenableColumns.DISPLAY_NAME, OpenableColumns.SIZE };

    private static File movie(Context context, Uri uri) {
        String name = uri.getLastPathSegment();
        if (name == null || uri.getPathSegments().size() != 1
                || !name.matches("(win|loss)-[0-9]{8}-[0-9]{6}-[0-9]{3}\\.mov")) return null;
        File file = new File(new File(RomLook.dataDir(context), "replays"), name);
        return file.isFile() && file.length() > 0 ? file : null;
    }

    /** Only the exact file closed by battle_clip.c gets a temporary grant. */
    static Intent share(Context context, File file) {
        Uri uri = new Uri.Builder().scheme("content").authority(context.getPackageName() + ".replays")
                .appendPath(file.getName()).build();
        if (!file.equals(movie(context, uri))) return null;
        Intent send = new Intent(Intent.ACTION_SEND).setType(TYPE);
        send.putExtra(Intent.EXTRA_STREAM, uri);
        send.setClipData(ClipData.newRawUri(file.getName(), uri));
        return send.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
    }

    @Override public boolean onCreate() { return true; }
    @Override public String getType(Uri uri) { return TYPE; }

    @Override
    public ParcelFileDescriptor openFile(Uri uri, String mode) throws FileNotFoundException {
        File file = movie(getContext(), uri);
        if (file == null || !"r".equals(mode)) throw new FileNotFoundException();
        return ParcelFileDescriptor.open(file, ParcelFileDescriptor.MODE_READ_ONLY);
    }

    @Override
    public Cursor query(Uri uri, String[] projection, String selection, String[] args, String order) {
        File file = movie(getContext(), uri);
        if (file == null) return null;
        String[] columns = projection == null ? COLUMNS : projection;
        MatrixCursor cursor = new MatrixCursor(columns, 1);
        MatrixCursor.RowBuilder row = cursor.newRow();
        for (String column : columns) {
            if (OpenableColumns.DISPLAY_NAME.equals(column)) row.add(file.getName());
            else if (OpenableColumns.SIZE.equals(column)) row.add(file.length());
            else row.add(null);
        }
        return cursor;
    }

    @Override public Uri insert(Uri uri, ContentValues values) { throw new UnsupportedOperationException(); }
    @Override public int update(Uri uri, ContentValues values, String where, String[] args) { throw new UnsupportedOperationException(); }
    @Override public int delete(Uri uri, String where, String[] args) { throw new UnsupportedOperationException(); }
}
