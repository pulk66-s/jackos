#include <efi/efi.h>
#include <efi/efilib.h>

EFI_STATUS
efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable) {
    InitializeLib(ImageHandle, SystemTable);

    Print(L"Hello UEFI world!\n");
    Print(L"Firmware is running my code.\n");

    while (1); // boucle infinie pour voir le résultat

    return EFI_SUCCESS;
}
