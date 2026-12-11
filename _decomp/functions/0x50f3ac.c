// rea decompile_all
// name: FUN_0050f3ac
// address: 0x50f3ac
// body: available
// range: 0x50f3ac-0x50f708 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


undefined1
FUN_0050f3ac(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,undefined4 param_5
            ,undefined1 param_6,int *param_7,int *param_8,int *param_9,int param_10)

{
  char cVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  int iVar6;
  undefined4 uVar7;
  undefined1 local_94 [8];
  undefined1 local_8c [36];
  undefined1 local_68 [4];
  int local_64;
  int local_60;
  undefined1 local_44 [48];
  char local_14;
  undefined1 local_13;
  undefined1 local_9;
  undefined4 local_8;
  
  local_9 = 1;
  local_8 = param_2;
  iVar2 = FUN_0056d940(param_1);
  if (iVar2 != 0) {
    iVar2 = FUN_0056d940(param_1);
    if (param_7 != (int *)0x0) {
      iVar3 = (**(code **)(*param_7 + 0x20))();
      if (param_9[3] <= iVar3) {
        iVar3 = (**(code **)(*param_7 + 0x2c))();
        if (((param_9[2] <= iVar3) && (-1 < *param_9)) && (-1 < param_9[1])) {
          cVar1 = FUN_005606e4(iVar2,*(undefined4 *)(param_1 + 0x34));
          if (cVar1 != '\0') {
            iVar3 = *(int *)(*(int *)(iVar2 + 0x7894) + 8 + *(int *)(param_1 + 0x34) * 300);
            if (iVar3 <= param_10) {
              param_10 = iVar3 + -1;
            }
            local_13 = 0;
            FUN_0050c97c(local_44,local_8,0);
            if (local_14 == '\x03') {
              local_9 = 0;
            }
            else {
              FUN_0050c930(local_44,local_68);
              FUN_0050df8c(param_1,local_68,param_10,param_4,param_5,param_7,param_8,param_9);
              local_64 = local_64 + *param_8;
              local_60 = local_60 + param_8[1];
              cVar1 = FUN_005606c0(iVar2,*(undefined4 *)(param_1 + 0x30));
              if ((cVar1 != '\0') &&
                 ((param_10 != 0 ||
                  ((*(ushort *)(*(int *)(iVar2 + 0x788c) + 0x22 + *(int *)(param_1 + 0x30) * 0x38) &
                   2) != 2)))) {
                FUN_00523da0(param_7,param_9,local_68,param_6,param_10,
                             *(int *)(iVar2 + 0x788c) + *(int *)(param_1 + 0x30) * 0x38);
              }
              iVar3 = *(int *)(iVar2 + 0x7894) + *(int *)(param_1 + 0x34) * 300;
              if (-1 < *(int *)(iVar3 + 0x8c)) {
                uVar7 = 1;
                iVar6 = *(int *)(iVar2 + 0x788c) + *(int *)(iVar3 + 0x8c) * 0x38;
                FUN_0055af0c(param_7,0,0,local_8c);
                puVar5 = local_8c;
                FUN_00407b80(*param_9,param_9[1],local_94,puVar5,iVar6,uVar7);
                FUN_00525ecc(param_7,local_94,param_10,puVar5,iVar6,uVar7);
              }
              if (-1 < *(int *)(iVar3 + 0x90)) {
                uVar7 = 1;
                iVar6 = *(int *)(iVar2 + 0x788c) + *(int *)(iVar3 + 0x90) * 0x38;
                FUN_0055af0c(param_7,0,0,local_8c);
                puVar5 = local_8c;
                iVar4 = FUN_004b5f40(*(int *)(iVar2 + 0x788c) + *(int *)(iVar3 + 0x90) * 0x38);
                FUN_00407b80(param_9[2] - iVar4,param_9[1],local_94,puVar5,iVar6,uVar7);
                FUN_00525ecc(param_7,local_94,param_10,puVar5,iVar6,uVar7);
              }
              if (-1 < *(int *)(iVar3 + 0x94)) {
                uVar7 = 1;
                iVar6 = *(int *)(iVar2 + 0x788c) + *(int *)(iVar3 + 0x94) * 0x38;
                FUN_0055af0c(param_7,0,0,local_8c);
                puVar5 = local_8c;
                iVar4 = FUN_004b5f78(*(int *)(iVar2 + 0x788c) + *(int *)(iVar3 + 0x94) * 0x38);
                FUN_00407b80(0,param_9[3] - iVar4,local_94,puVar5,iVar6,uVar7);
                FUN_00525ecc(param_7,local_94,param_10,puVar5,iVar6,uVar7);
              }
              if (-1 < *(int *)(iVar3 + 0x98)) {
                uVar7 = 1;
                iVar6 = *(int *)(iVar2 + 0x788c) + *(int *)(iVar3 + 0x98) * 0x38;
                FUN_0055af0c(param_7,0,0,local_8c);
                puVar5 = local_8c;
                iVar4 = FUN_004b5f78(*(int *)(iVar2 + 0x788c) + *(int *)(iVar3 + 0x98) * 0x38);
                iVar4 = param_9[3] - iVar4;
                iVar2 = FUN_004b5f40(*(int *)(iVar2 + 0x788c) + *(int *)(iVar3 + 0x98) * 0x38);
                FUN_00407b80(param_9[2] - iVar2,iVar4,local_94,puVar5,iVar6,uVar7);
                FUN_00525ecc(param_7,local_94,param_10,puVar5,iVar6,uVar7);
              }
            }
          }
        }
      }
    }
  }
  return local_9;
}

