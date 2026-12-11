// rea decompile_all
// name: FUN_006573f0
// address: 0x6573f0
// body: available
// range: 0x6573f0-0x65766d inclusive
// range: 0x657675-0x65768f inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x657411 (push 0x657690 followed by fs-segment stack chaining); handler 0x657690 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65747e (push 0x65766e followed by fs-segment stack chaining); handler 0x65766e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006573f0(int param_1)

{
  undefined1 *puVar1;
  uint uVar2;
  char *pcVar3;
  int iVar4;
  undefined4 *in_FS_OFFSET;
  ULONG UVar5;
  undefined4 uStack_44;
  undefined1 *puStack_40;
  undefined1 *puStack_3c;
  undefined4 uStack_38;
  undefined1 *puStack_34;
  undefined1 *puStack_30;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  in_addr local_18;
  _union_1226 *local_14;
  int local_10;
  int local_c;
  undefined4 local_8;
  
  puStack_30 = (undefined1 *)((int)register0x00000010 + -4);
  local_24 = 0;
  local_20 = 0;
  local_1c = 0;
  puStack_34 = &LAB_00657690;
  uStack_38 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_38;
  *(undefined1 *)(param_1 + 0x1d8) = 0;
  puStack_3c = (undefined1 *)0x657426;
  local_8 = param_1;
  FUN_00656fa0(param_1);
  if (*(int *)(local_8 + 0x34) == -1) {
    puStack_3c = (undefined1 *)0x657440;
    FUN_004124e0(PTR_DAT_00656c4c,1,s_Error_initializing_ICMP_Handle_006576a8);
    puStack_3c = (undefined1 *)0x657445;
    FUN_00404c50();
  }
  puStack_3c = (undefined1 *)0x657453;
  local_10 = FUN_00402ee0(*(undefined4 *)(local_8 + 0x1d4));
  local_c = *(int *)(local_8 + 0x1d4) + 0x2c;
  puStack_3c = (undefined1 *)0x657470;
  local_14 = (_union_1226 *)FUN_00402ee0(local_c);
  puStack_40 = &LAB_0065766e;
  uStack_44 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_44;
  puVar1 = *(undefined1 **)(local_8 + 0x214);
  *puVar1 = 0xff;
  puVar1[1] = 0;
  puVar1[2] = 0;
  puVar1[3] = 0;
  *(undefined4 *)(puVar1 + 4) = 0;
  puStack_3c = (undefined1 *)((int)register0x00000010 + -4);
  FUN_00403aac(local_10,*(undefined4 *)(local_8 + 0x1d4),0x23);
  iVar4 = *(int *)(local_8 + 0x240);
  if (0 < iVar4) {
    do {
      FUN_0047a738(*(undefined4 *)PTR_DAT_007870d0);
      if (*(char *)(local_8 + 0x1d8) != '\0') {
        *(undefined1 *)(local_8 + 0x1d8) = 0;
        FUN_00404cfc();
        puVar1 = puStack_30;
        *in_FS_OFFSET = uStack_38;
        puStack_30 = &LAB_00657697;
        puStack_34 = (undefined1 *)0x65768f;
        FUN_00405300(&local_24,3,puVar1);
        return;
      }
      (**(code **)(local_8 + 0x210))();
      local_18.S_un = (_union_1226)*(_union_1226 *)&local_14->S_un_b;
      UVar5 = local_14[1].S_addr;
      if (UVar5 == 0) {
        if (*(short *)(local_8 + 0x23a) != 0) {
          uVar2 = (uint)local_14[3].S_un_w.s_w1;
          UVar5 = local_14[2].S_addr;
          pcVar3 = inet_ntoa(local_18);
          FUN_0040dfc4(pcVar3,&local_1c);
          (**(code **)(local_8 + 0x238))
                    (*(undefined4 *)(local_8 + 0x23c),local_8,local_1c,UVar5,uVar2);
        }
      }
      else if (UVar5 - 0x2afa < 2) {
        if (*(short *)(local_8 + 0x1fa) != 0) {
          pcVar3 = inet_ntoa(local_18);
          FUN_0040dfc4(pcVar3,&local_20);
          (**(code **)(local_8 + 0x1f8))(*(undefined4 *)(local_8 + 0x1fc),local_8,local_20);
        }
      }
      else if ((UVar5 == 0x2b02) && (*(short *)(local_8 + 0x1f2) != 0)) {
        (**(code **)(local_8 + 0x1f0))(*(undefined4 *)(local_8 + 500),local_8);
      }
      if (*(short *)(local_8 + 0x202) != 0) {
        pcVar3 = inet_ntoa(local_18);
        FUN_0040dfc4(pcVar3,&local_24);
        (**(code **)(local_8 + 0x200))
                  (*(undefined4 *)(local_8 + 0x204),local_8,local_14[1].S_addr,local_24);
      }
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
  }
  puVar1 = puStack_3c;
  *in_FS_OFFSET = uStack_44;
  puStack_3c = (undefined1 *)0x657675;
  if (local_10 != 0) {
    puStack_40 = (undefined1 *)0x65765c;
    FUN_00402f10(local_10,*(undefined4 *)(local_8 + 0x1d4),puVar1);
  }
  if (local_14 != (_union_1226 *)0x0) {
    puStack_40 = (undefined1 *)0x65766d;
    FUN_00402f10(local_14,local_c);
  }
  return;
}

