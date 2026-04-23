public class SyncTest{
	public static void main(String[] args) throws InterruptedException{
	BankAccount account  = new BankAccount(1000);

	Thread threadA = new Thread(() -> {
	for(int i = 0; i <100; i++) {
	account.syncWithdraw(10);
}
});

        Thread threadB = new Thread(() -> {
            for (int i = 0; i < 100; i++) {
                account.syncWithdraw(10);
            }
        });

        threadA.start();
        threadB.start();

        threadA.join();
        threadB.join();

        System.out.println("Final Balance (Synchronized): $" + account.getBalance());
    }
}


