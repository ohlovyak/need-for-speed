public class Sieve {
    public static int sieve(int n) {
        if (n < 2) return 0;
        boolean[] isPrime = new boolean[n + 1];
        for (int i = 2; i <= n; i++) isPrime[i] = true;
        int count = 0;
        for (int i = 2; i <= n; i++) {
            if (isPrime[i]) {
                count++;
                for (int j = i * 2; j <= n; j += i) isPrime[j] = false;
            }
        }
        return count;
    }

    public static void main(String[] args) {
        int n = args.length > 0 ? Integer.parseInt(args[0]) : 10_000_000;
        long start = System.nanoTime();
        int result = sieve(n);
        double ms = (System.nanoTime() - start) / 1_000_000.0;
        System.out.printf("benchmark=sieve language=java time_ms=%.2f result=%d%n", ms, result);
    }
}
