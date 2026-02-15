public class Fibonacci {
    public static long fib(int n) {
        if (n <= 1) return n;
        long a = 0, b = 1;
        for (int i = 2; i <= n; i++) {
            long t = a + b;
            a = b;
            b = t;
        }
        return b;
    }

    public static void main(String[] args) {
        int n = args.length > 0 ? Integer.parseInt(args[0]) : 40;
        int runs = args.length > 1 ? Integer.parseInt(args[1]) : 10;
        long start = System.nanoTime();
        long result = 0;
        for (int i = 0; i < runs; i++) result = fib(n);
        double ms = (System.nanoTime() - start) / 1_000_000.0;
        System.out.printf("benchmark=fibonacci language=java time_ms=%.2f result=%d%n", ms, result);
    }
}
