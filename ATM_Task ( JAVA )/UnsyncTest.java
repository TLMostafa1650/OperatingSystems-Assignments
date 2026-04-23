public class UnsyncTest{
 public static void main(String[] args) throws InterruptedException {
  BankAccount account = new BankAccount(1000);

Thread threadA = new Thread(() -> {
for(int i = 0; i <100; i++){
account.withdraw(10);
}});


 Thread threadB = new Thread(() -> {
            for (int i = 0; i < 100; i++) {
                account.withdraw(10);
            }
        });

        threadA.start();
        threadB.start();

        threadA.join();
        threadB.join();

	System.out.println("Your Balance (Unsynchronized) Is: $" + account.getBalance());


}
}
