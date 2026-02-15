import java.util.Random;

public class Quicksort {
    static int partition(int[] a, int lo, int hi) {
        int p = a[hi];
        int i = lo;
        for (int j = lo; j < hi; j++) {
            if (a[j] <= p) {
                int t = a[i];
                a[i] = a[j];
                a[j] = t;
                i++;
            }
        }
        int t = a[i];
        a[i] = a[hi];
        a[hi] = t;
        return i;
    }

    static void quicksort(int[] a, int lo, int hi) {
        if (lo < hi) {
            int p = partition(a, lo, hi);
            quicksort(a, lo, p - 1);
            quicksort(a, p + 1, hi);
        }
    }

    public static void main(String[] args) {
        int n = args.length > 0 ? Integer.parseInt(args[0]) : 2_000_000;
        int[] a = new int[n];
        Random r = new Random(42);
        for (int i = 0; i < n; i++) a[i] = r.nextInt();
        long start = System.nanoTime();
        quicksort(a, 0, n - 1);
        double ms = (System.nanoTime() - start) / 1_000_000.0;
        long sum = 0;
        for (int x : a) sum += x;
        System.out.printf("benchmark=quicksort language=java time_ms=%.2f result=%d%n", ms, sum);
    }
}
