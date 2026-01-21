#include <efi/efi.h>
#include <efi/efilib.h>

EFI_STATUS efi_main(EFI_HANDLE image, EFI_SYSTEM_TABLE *table)
{
    InitializeLib(image, table);
    Print(L"Hello, UEFI World!\n");
    Print(L"UEFI Application is running successfully.\n");
    while (1);
    return EFI_SUCCESS;
}
