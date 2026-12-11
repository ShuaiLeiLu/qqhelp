// rea decompile_all
// name: FUN_005e3118
// address: 0x5e3118
// body: available
// range: 0x5e3118-0x5e3329 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x5e3145 (push 0x5e332a followed by fs-segment stack chaining); handler 0x5e332a lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_005e3118(int param_1,int param_2,int param_3)

{
  int *piVar1;
  undefined1 *puVar2;
  int iVar3;
  char cVar4;
  int iVar5;
  undefined4 uVar6;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  int local_1c [3];
  char local_d;
  int local_c;
  int local_8;
  
  puStack_3c = (undefined1 *)(local_1c + 6);
  local_2c = 0;
  local_28 = 0;
  local_24 = 0;
  local_20 = 0;
  local_1c[1] = 0;
  puStack_40 = &LAB_005e332a;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  *(int *)(param_1 + 0x108) = *(int *)(param_1 + 0x108) + 1;
  piVar1 = local_1c + 6;
  local_c = param_3;
  local_8 = param_1;
  if (*(int *)(param_2 + 0xc0) == 0) {
    local_1c[0] = 0;
    iVar5 = (**(code **)(**(int **)(param_3 + 0xa0) + 0x14))();
    if (-1 < iVar5 + -1) {
      local_1c[2] = 0;
      iVar3 = local_1c[0];
      do {
        local_1c[0] = iVar3;
        (**(code **)(**(int **)(local_c + 0xa0) + 0xc))
                  (*(int **)(local_c + 0xa0),local_1c[2],local_1c + 1);
        FUN_00597884(local_1c + 1,&DAT_005e3344,1,&local_20,1);
        local_1c[0] = FUN_005c5114(local_20);
        if (local_1c[0] != 0) break;
        local_1c[2] = local_1c[2] + 1;
        iVar5 = iVar5 + -1;
        iVar3 = 0;
      } while (iVar5 != 0);
    }
    if (*(short *)(local_8 + 0x15a) != 0) {
      (**(code **)(local_8 + 0x158))
                (*(undefined4 *)(local_8 + 0x15c),local_8,local_1c,*(undefined4 *)(local_c + 0xa0));
    }
    if (local_1c[0] == 0) {
      local_d = '\0';
      goto LAB_005e3307;
    }
    uVar6 = (**(code **)(local_1c[0] + 0x1c))(local_1c[0],1);
    *(undefined4 *)(param_2 + 0xc0) = uVar6;
    piVar1 = (int *)puStack_3c;
  }
  puStack_3c = (undefined1 *)piVar1;
  piVar1 = *(int **)(param_2 + 0xc0);
  (**(code **)(*piVar1 + 0x18))(piVar1,*(undefined4 *)(param_2 + 0xac));
  (**(code **)(*piVar1 + 0x14))(piVar1,*(undefined4 *)(param_2 + 0xa0));
  (**(code **)(**(int **)(param_2 + 0xc0) + 0x28))(*(int **)(param_2 + 0xc0),&local_24);
  FUN_005c4cbc(piVar1[2],s_Authorization_005e3350,local_24);
  FUN_005c51e4(piVar1,*(undefined4 *)(local_c + 0xa0));
  local_d = '\0';
  do {
    while( true ) {
      cVar4 = FUN_005c52a4(piVar1);
      if (cVar4 != '\0') break;
      if (*(short *)(local_8 + 0x16a) == 0) {
        local_d = '\0';
        goto LAB_005e3307;
      }
      (**(code **)(*piVar1 + 0x18))(piVar1,*(undefined4 *)(param_2 + 0xac));
      (**(code **)(*piVar1 + 0x14))(piVar1,*(undefined4 *)(param_2 + 0xa0));
      (**(code **)(local_8 + 0x168))(*(undefined4 *)(local_8 + 0x16c),local_8,piVar1,&local_d);
      if (local_d == '\0') goto LAB_005e3307;
      *(undefined1 *)(param_2 + 0xbc) = 1;
      FUN_005c52e4(piVar1,&local_28);
      FUN_00405330(param_2 + 0xac,local_28);
      FUN_005c52b8(piVar1,&local_2c);
      FUN_00405330(param_2 + 0xa0,local_2c);
    }
    if (cVar4 == '\x01') {
      local_d = '\x01';
      goto LAB_005e3307;
    }
  } while (cVar4 != '\x02');
  local_d = '\0';
LAB_005e3307:
  puVar2 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = &LAB_005e3331;
  puStack_40 = (undefined1 *)0x5e3321;
  FUN_00405300(&local_2c,4,puVar2);
  puStack_40 = (undefined1 *)0x5e3329;
  FUN_004052dc(local_1c + 1);
  return;
}

