// Advent of Code input loader.
//
// Standalone:  java loader.java day05   -> prints the input for day 5
// As a library: String input = loader.loadInput();           // day taken from the calling class name
//               String input = loader.loadInput("day05");    // day taken from the given name/file name
//
// The day is the last number in the name (day05, 5, d_5_solution, day05.java).
// Inputs are cached in ./inputs/dayNN.txt; if missing they are downloaded with curl
// using the session cookie from the AOC_SESSION env var or a ./.session file.
// The year defaults to 2026 and can be overridden with the AOC_YEAR env var.

package loader;

import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;

public class loader {
    public static int parseDay(String path) {
        String stem = Path.of(path).getFileName().toString();
        int dot = stem.lastIndexOf('.');
        if (dot > 0) stem = stem.substring(0, dot);
        int end = stem.length() - 1;
        while (end >= 0 && !Character.isDigit(stem.charAt(end))) --end;
        if (end < 0) throw new IllegalArgumentException("no day number found in name: " + path);
        int begin = end;
        while (begin > 0 && Character.isDigit(stem.charAt(begin - 1))) --begin;
        int day = Integer.parseInt(stem.substring(begin, end + 1));
        if (day < 1 || day > 25) throw new IllegalArgumentException("day out of range (1-25): " + day);
        return day;
    }

    private static String sessionToken() throws IOException {
        String token = System.getenv("AOC_SESSION");
        if (token != null) token = token.trim();
        else if (Files.exists(Path.of(".session"))) token = Files.readString(Path.of(".session")).trim();
        if (token == null || token.isEmpty())
            throw new IllegalStateException("no session cookie: set AOC_SESSION or create a .session file");
        for (char c : token.toCharArray())
            if (!(c < 128 && Character.isLetterOrDigit(c)))
                throw new IllegalStateException("session cookie contains invalid characters");
        return token;
    }

    /** Loads the input for the day encoded in the name of the calling class. */
    public static String loadInput() {
        Class<?> caller = StackWalker.getInstance(StackWalker.Option.RETAIN_CLASS_REFERENCE).getCallerClass();
        return loadInput(caller.getSimpleName());
    }

    public static String loadInput(String dayFile) {
        try {
            int day = parseDay(dayFile);
            Path cache = Path.of("inputs", String.format("day%02d.txt", day));

            if (Files.exists(cache) && Files.size(cache) > 0) return Files.readString(cache, StandardCharsets.UTF_8);

            String yearEnv = System.getenv("AOC_YEAR");
            int year = yearEnv != null ? Integer.parseInt(yearEnv.trim()) : 2026;
            if (year < 2015) throw new IllegalStateException("invalid AOC_YEAR");

            Files.createDirectories(cache.getParent());
            Path tmp = Path.of(cache + ".part");
            Process p = new ProcessBuilder("curl", "-fsSL", "-A", "aoc-loader (personal use)",
                    "-H", "Cookie: session=" + sessionToken(), "-o", tmp.toString(),
                    "https://adventofcode.com/" + year + "/day/" + day + "/input")
                    .inheritIO().start();
            int rc = p.waitFor();
            if (rc != 0) {
                Files.deleteIfExists(tmp);
                throw new IllegalStateException("download failed (curl exit " + rc
                        + "); check the session cookie and that the day is unlocked");
            }
            Files.move(tmp, cache, StandardCopyOption.REPLACE_EXISTING);
            return Files.readString(cache, StandardCharsets.UTF_8);
        } catch (IOException e) {
            throw new IllegalStateException(e.getMessage(), e);
        } catch (InterruptedException e) {
            Thread.currentThread().interrupt();
            throw new IllegalStateException("interrupted while downloading input", e);
        }
    }

    public static void main(String[] args) {
        if (args.length != 1) {
            System.err.println("usage: java loader.java <dayNN>");
            System.exit(2);
        }
        try {
            System.out.print(loadInput(args[0]));
        } catch (RuntimeException e) {
            System.err.println("error: " + e.getMessage());
            System.exit(1);
        }
    }
}
