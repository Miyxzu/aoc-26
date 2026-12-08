package day2;

import loader.loader;

public class fulminatingFarmland02 {
    public static void main(String[] args) {
        String input;
        if (args.length > 0 && args[0].equals("-")) {
            input = System.console().readLine();
        } else if (args.length > 0) {
            input = String.join(" ", args);
        } else {
            input = loader.loadInput();
        }

        int distance;
        char waypoint;
        String currentTraveled;
    }
}
