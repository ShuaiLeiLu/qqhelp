// rea decompile_all
// name: FUN_00522d78
// address: 0x522d78
// body: available
// range: 0x522d78-0x52311d inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00522d78(undefined4 param_1,int *param_2,int *param_3,int param_4,int param_5,int param_6,
                 int *param_7)

{
  int iVar1;
  char cVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_40;
  uint local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c [3];
  int local_10;
  int local_c;
  undefined4 local_8;
  
  local_8 = param_1;
  iVar3 = (**(code **)(*param_2 + 0x2c))();
  iVar1 = *param_7;
  iVar4 = FUN_0055aa54(param_3,1);
  local_2c = FUN_0043da8c(iVar4 + -1,(iVar3 - iVar1) + -1);
  iVar3 = (**(code **)(*param_2 + 0x20))();
  iVar1 = param_7[1];
  iVar4 = FUN_0055aa68(param_3,1);
  local_30 = FUN_0043da8c(iVar4 + -1,(iVar3 - iVar1) + -1);
  if (param_6 == -1) {
    cVar2 = FUN_0050b4d0(param_2,&local_c,local_1c);
    if (((cVar2 != '\0') && (cVar2 = FUN_0050b4d0(local_8,&local_10,&local_20), cVar2 != '\0')) &&
       (-1 < local_30)) {
      local_54 = local_30 + 1;
      local_28 = 0;
      do {
        iVar1 = param_7[1];
        iVar3 = (param_3[1] + local_28) * local_20 + local_10;
        if (-1 < local_2c) {
          iVar5 = local_2c + 1;
          iVar4 = 0;
          do {
            local_3c = *(uint *)(iVar3 + (*param_3 + iVar4) * 4) & 0xffffff;
            if (local_3c == 0xff00ff) {
              *(undefined4 *)(iVar3 + (*param_3 + iVar4) * 4) =
                   *(undefined4 *)
                    ((iVar1 + local_28) * local_1c[0] + local_c + (*param_7 + iVar4) * 4);
            }
            iVar4 = iVar4 + 1;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        local_28 = local_28 + 1;
        local_54 = local_54 + -1;
      } while (local_54 != 0);
    }
  }
  else {
    local_50 = *(int *)(*(int *)(param_5 + 0x788c) + param_6 * 0x38);
    if (local_50 == 0) {
      local_50 = *(int *)(param_5 + 0x7a80);
    }
    local_34 = FUN_004b5f40(*(int *)(param_5 + 0x788c) + param_6 * 0x38);
    local_38 = FUN_004b5f78(*(int *)(param_5 + 0x788c) + param_6 * 0x38);
    if (param_4 == 0xd) {
      local_4c = *(int *)(*(int *)(param_5 + 0x788c) + 0xc + param_6 * 0x38);
      local_48 = *(int *)(*(int *)(param_5 + 0x788c) + 0x10 + param_6 * 0x38);
    }
    else if (param_4 == 0xe) {
      FUN_00407b80((*(int *)(*(int *)(param_5 + 0x788c) + 0xc + param_6 * 0x38) + local_34) -
                   (int)*(short *)(*(int *)(param_5 + 0x788c) + 0x30 + param_6 * 0x38),
                   *(undefined4 *)(*(int *)(param_5 + 0x788c) + 0x10 + param_6 * 0x38),&local_4c);
    }
    else if (param_4 == 0x10) {
      FUN_00407b80(*(undefined4 *)(*(int *)(param_5 + 0x788c) + 0xc + param_6 * 0x38),
                   (*(int *)(*(int *)(param_5 + 0x788c) + 0x10 + param_6 * 0x38) + local_38) -
                   (int)*(short *)(*(int *)(param_5 + 0x788c) + 0x32 + param_6 * 0x38),&local_4c);
    }
    else if (param_4 == 0x11) {
      FUN_00407b80((*(int *)(*(int *)(param_5 + 0x788c) + 0xc + param_6 * 0x38) + local_34) -
                   (int)*(short *)(*(int *)(param_5 + 0x788c) + 0x30 + param_6 * 0x38),
                   (*(int *)(*(int *)(param_5 + 0x788c) + 0x10 + param_6 * 0x38) + local_38) -
                   (int)*(short *)(*(int *)(param_5 + 0x788c) + 0x32 + param_6 * 0x38),&local_4c);
    }
    else {
      local_4c = *(int *)(*(int *)(param_5 + 0x788c) + 0xc + param_6 * 0x38);
      local_48 = *(int *)(*(int *)(param_5 + 0x788c) + 0x10 + param_6 * 0x38);
    }
    cVar2 = FUN_0050b4d0(param_2,&local_c,local_1c);
    if ((((cVar2 != '\0') && (cVar2 = FUN_0050b4d0(local_8,&local_10,&local_20), cVar2 != '\0')) &&
        (cVar2 = FUN_0050b4d0(local_50,&local_40,&local_24), cVar2 != '\0')) && (-1 < local_30)) {
      local_54 = local_30 + 1;
      local_28 = 0;
      do {
        iVar1 = param_7[1];
        iVar3 = param_3[1];
        if (-1 < local_2c) {
          iVar5 = local_2c + 1;
          iVar4 = 0;
          do {
            local_3c = *(uint *)((local_48 + local_28) * local_24 + local_40 +
                                (local_4c + iVar4) * 4) & 0xffffff;
            if (local_3c == 0xff00ff) {
              *(undefined4 *)((iVar3 + local_28) * local_20 + local_10 + (*param_3 + iVar4) * 4) =
                   *(undefined4 *)
                    ((iVar1 + local_28) * local_1c[0] + local_c + (*param_7 + iVar4) * 4);
            }
            iVar4 = iVar4 + 1;
            iVar5 = iVar5 + -1;
          } while (iVar5 != 0);
        }
        local_28 = local_28 + 1;
        local_54 = local_54 + -1;
      } while (local_54 != 0);
    }
  }
  return;
}

