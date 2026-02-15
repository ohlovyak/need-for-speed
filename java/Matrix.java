public class Matrix {
    public static void matmul(int n, double[] A, double[] B, double[] C) {
        for (int i = 0; i < n; i++) {
            for (int k = 0; k < n; k++) {
                double a = A[i * n + k];
                for (int j = 0; j < n; j++) {
                    C[i * n + j] += a * B[k * n + j];
                }
            }
        }
    }

    public static void main(String[] args) {
        int n = args.length > 0 ? Integer.parseInt(args[0]) : 400;
        double[] A = new double[n * n];
        double[] B = new double[n * n];
        double[] C = new double[n * n];
        for (int i = 0; i < n * n; i++) {
            A[i] = 0.1;
            B[i] = 0.2;
        }
        long start = System.nanoTime();
        matmul(n, A, B, C);
        double ms = (System.nanoTime() - start) / 1_000_000.0;
        double sum = 0;
        for (double x : C) sum += x;
        System.out.printf("benchmark=matrix language=java time_ms=%.2f result=%.0f%n", ms, sum);
    }
}
