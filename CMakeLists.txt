cmake_minimum_required(VERSION 3.21)
project(NexusBank LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt6 6.8 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()
set(src "Bank Simulator")
qt_add_executable(NexusBank
    "${src}/main.cpp"
    "${src}/AccountManager.cpp"
    "${src}/AccountStorage.cpp"
    "${src}/BankWindow.cpp"
    "${src}/CheckBalance.cpp"
    "${src}/CreateAccount.cpp"
    "${src}/DailyWithdrawal.cpp"
    "${src}/DashboardPage.cpp"
    "${src}/DateTime.cpp"
    "${src}/DepositMoney.cpp"
    "${src}/Exit.cpp"
    "${src}/LoadAccount.cpp"
    "${src}/LoadTransactionHistory.cpp"
    "${src}/Login.cpp"
    "${src}/LoginPage.cpp"
    "${src}/RegistrationPage.cpp"
    "${src}/SaveAccount.cpp"
    "${src}/SaveTransactionHistory.cpp"
    "${src}/TransactionHistory.cpp"
    "${src}/TransactionReceipt.cpp"
    "${src}/TransferMoney.cpp"
    "${src}/TransferStorage.cpp"
    "${src}/WelcomeMenu.cpp"
    "${src}/WithdrawMoney.cpp"
)
target_link_libraries(NexusBank PRIVATE Qt6::Widgets)
if(EMSCRIPTEN)
    target_link_options(NexusBank PRIVATE -sASYNCIFY -Os -sASYNCIFY_STACK_SIZE=131072)
endif()
