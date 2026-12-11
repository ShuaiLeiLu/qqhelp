// rea decompile_all
// name: FUN_004c7abc
// address: 0x4c7abc
// body: available
// range: 0x4c7abc-0x4c7cbc inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004c7abc(int param_1,int param_2,int param_3)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined4 local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  undefined1 local_1c [16];
  
  DAT_0078cb3a = 0xff;
  FUN_00414340(param_1 + 0x224);
  uVar2 = FUN_00515d88(param_2,param_3);
  *(undefined4 *)(param_1 + 0x224) = uVar2;
  FUN_004c74e4(param_1);
  if (*(int *)(param_1 + 0x228) != 0) {
    FUN_00414340(param_1 + 0x228);
  }
  uVar2 = FUN_004c7678(param_1);
  *(undefined4 *)(param_1 + 0x228) = uVar2;
  FUN_0043c8ec(*(undefined4 *)(param_1 + 0x224),7);
  if ((*(int *)(*(int *)(*(int *)PTR_DAT_00786e3c + 0x7894) + 0x40 + *(int *)(param_1 + 0x238) * 300
               ) == 100) && (-1 < *(int *)(param_1 + 0x23c))) {
    (**(code **)(**(int **)(param_1 + 0x224) + 8))
              (*(int **)(param_1 + 0x224),*(undefined4 *)(param_1 + 0x228));
  }
  else {
    FUN_0042742c(0,0,param_2,local_1c,param_3);
    puVar6 = local_1c;
    FUN_0043b8dc(*(undefined4 *)(DAT_0078cb30 + 0xb8));
    uVar2 = FUN_00436ed0();
    FUN_00510860(uVar2,puVar6,0xffffff);
    cVar1 = FUN_0050b4d0(*(undefined4 *)(param_1 + 0x228),&local_4c,&local_2c);
    if (cVar1 != '\0') {
      cVar1 = FUN_0050b4d0(*(undefined4 *)(param_1 + 0x224),&local_50,&local_30);
      if (cVar1 != '\0') {
        cVar1 = FUN_0050b4d0(*(undefined4 *)(param_1 + 0x230),&local_48,&local_28);
        if (cVar1 != '\0') {
          cVar1 = FUN_0050b4d0(*(undefined4 *)(DAT_0078cb30 + 0xb8),&local_44,&local_24);
          if ((cVar1 != '\0') && (-1 < param_3 + -1)) {
            iVar5 = 0;
            local_20 = param_3;
            do {
              local_3c = local_2c * iVar5 + local_4c;
              local_40 = local_30 * iVar5 + local_50;
              local_38 = local_28 * iVar5 + local_48;
              local_34 = local_24 * iVar5 + local_44;
              if (-1 < param_2 + -1) {
                iVar3 = 0;
                iVar4 = param_2;
                do {
                  if (*(char *)(local_38 + 2 + iVar3 * 4) == -1) {
                    local_54 = (uint)(byte)(-*(char *)(local_34 + 2 + iVar3 * 4) - 1) << 0x18;
                  }
                  else {
                    local_54 = CONCAT13(0xff,(int3)*(undefined4 *)(local_3c + iVar3 * 4));
                  }
                  *(int *)(local_40 + iVar3 * 4) = local_54;
                  iVar3 = iVar3 + 1;
                  iVar4 = iVar4 + -1;
                } while (iVar4 != 0);
              }
              iVar5 = iVar5 + 1;
              local_20 = local_20 + -1;
            } while (local_20 != 0);
          }
        }
      }
    }
  }
  if (*(int *)(param_1 + 0x228) != 0) {
    FUN_00414340(param_1 + 0x228);
  }
  return;
}

