// rea decompile_all
// name: FUN_00615164
// address: 0x615164
// body: available
// range: 0x615164-0x6152cd inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61517e (push 0x6152f0 followed by fs-segment stack chaining); handler 0x6152f0 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x61519e (push 0x6152ce followed by fs-segment stack chaining); handler 0x6152ce lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_00615164(int *param_1)

{
  byte bVar1;
  undefined1 *puVar2;
  char cVar3;
  short sVar4;
  int iVar5;
  undefined2 extraout_var;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_34;
  undefined1 *puStack_30;
  undefined1 *puStack_2c;
  undefined4 uStack_28;
  undefined1 *puStack_24;
  undefined1 *puStack_20;
  undefined4 local_10;
  undefined4 local_c;
  undefined4 local_8;
  
  puStack_20 = (undefined1 *)((int)register0x00000010 + -4);
  local_c = 0;
  local_10 = 0;
  puStack_24 = &LAB_006152f0;
  uStack_28 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_28;
  puStack_2c = (undefined1 *)0x61518d;
  local_8 = param_1;
  iVar5 = FUN_006143e0(PTR_DAT_00614354,1);
  local_8[0x19] = iVar5;
  puStack_30 = &LAB_006152ce;
  uStack_34 = *in_FS_OFFSET;
  *in_FS_OFFSET = &uStack_34;
  puStack_2c = (undefined1 *)((int)register0x00000010 + -4);
  (**(code **)(*local_8 + 4))();
  local_8[0x13] = local_8[10];
  *(ushort *)(local_8 + 0x18) = (ushort)*(byte *)local_8[10];
  local_8[0x13] = local_8[0x13] + 1;
  if (local_8[4] <= (int)(short)local_8[0x18]) {
    FUN_004077e0(&PTR_DAT_0060ebc0,&local_c);
    FUN_0060edc0(local_c);
  }
  while( true ) {
    cVar3 = FUN_006149c8(local_8);
    if (cVar3 == '\0') break;
    bVar1 = *(byte *)local_8[0x13];
    local_8[0x13] = local_8[0x13] + 1;
    if (local_8[4] <= (int)(uint)bVar1) {
      FUN_004077e0(&PTR_DAT_0060ebc0,&local_10);
      FUN_0060edc0(local_10);
    }
    iVar5 = (int)CONCAT21((short)local_8[0x18],bVar1);
    sVar4 = FUN_006144c0(local_8[0x19],iVar5);
    if (sVar4 < 0) {
      (**(code **)*local_8)(local_8,(int)(short)local_8[0x18]);
      *(ushort *)(local_8 + 0x18) = (ushort)bVar1;
      if (*(short *)((int)local_8 + 0x62) < 0xfff) {
        FUN_00614470(local_8[0x19],iVar5,CONCAT22(extraout_var,*(undefined2 *)((int)local_8 + 0x62))
                    );
        *(short *)((int)local_8 + 0x62) = *(short *)((int)local_8 + 0x62) + 1;
      }
      else {
        (**(code **)(*local_8 + 4))();
      }
    }
    else {
      *(short *)(local_8 + 0x18) = sVar4;
    }
  }
  (**(code **)*local_8)(local_8,(int)(short)local_8[0x18]);
  puVar2 = puStack_2c;
  *in_FS_OFFSET = uStack_34;
  puStack_2c = &LAB_006152d5;
  puStack_30 = (undefined1 *)0x6152cd;
  FUN_004043ac(local_8[0x19],uStack_34,puVar2);
  return;
}

