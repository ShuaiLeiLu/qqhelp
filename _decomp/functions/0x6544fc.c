// rea decompile_all
// name: FUN_006544fc
// address: 0x6544fc
// body: available
// range: 0x6544fc-0x65467d inclusive
// range: 0x654685-0x6546d2 inclusive
// non_contiguous: true
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x65451d (push 0x6546d3 followed by fs-segment stack chaining); handler 0x6546d3 lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Ghidra Listing shows a Borland/Delphi-style SEH frame registration at 0x654546 (push 0x65467e followed by fs-segment stack chaining); handler 0x65467e lies outside this procedure's body, so callees, strings, and cross-references may omit the handler region.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_006544fc(int param_1,undefined4 param_2)

{
  undefined1 *puVar1;
  char cVar2;
  int *piVar3;
  undefined4 uVar4;
  int iVar5;
  int *unaff_EBX;
  int iVar6;
  undefined4 unaff_ESI;
  undefined4 unaff_EDI;
  undefined4 *in_FS_OFFSET;
  undefined4 uStack_30;
  undefined1 *local_2c;
  undefined1 *local_28;
  undefined4 local_24;
  undefined1 *local_20;
  undefined4 local_1c;
  undefined1 auStack_a [6];
  
  local_1c = auStack_a + 6;
  iVar5 = 5;
  do {
    iVar5 = iVar5 + -1;
  } while (iVar5 != 0);
  local_20 = &LAB_006546d3;
  local_24 = *in_FS_OFFSET;
  *in_FS_OFFSET = &local_24;
  puVar1 = auStack_a + 6;
  if (param_1 != 0) {
    local_28 = (undefined1 *)0x654538;
    piVar3 = (int *)FUN_0040437c(PTR_PTR_00426744,1);
    local_2c = &LAB_0065467e;
    uStack_30 = *in_FS_OFFSET;
    *in_FS_OFFSET = &uStack_30;
    local_28 = auStack_a + 6;
    iVar5 = FUN_0065448c(param_2,piVar3);
    if (iVar5 != 0) {
      FUN_00407318(auStack_a + -6,param_1);
      iVar5 = (**(code **)(*piVar3 + 0x14))();
      if (-1 < iVar5 + -2) {
        iVar5 = iVar5 + -1;
        iVar6 = 0;
        do {
          if ((unaff_EBX == (int *)0x0) ||
             (cVar2 = (**(code **)(*unaff_EBX + 0x10))(), cVar2 != '\x05')) {
            FUN_00404cfc();
            puVar1 = local_1c;
            goto LAB_00654685;
          }
          (**(code **)(*piVar3 + 0xc))(piVar3,iVar6,auStack_a + -0xe);
          FUN_00405b74(auStack_a + -10,unaff_EDI);
          uVar4 = (**(code **)(*unaff_EBX + 0x94))();
          cVar2 = FUN_005edd58(uVar4,unaff_ESI);
          if (cVar2 == '\0') {
            FUN_00404cfc();
            puVar1 = local_1c;
            goto LAB_00654685;
          }
          (**(code **)(*piVar3 + 0xc))(piVar3,iVar6,&local_24);
          FUN_00405b74(&local_20,local_24);
          (**(code **)(*unaff_EBX + 0x24))(unaff_EBX,local_20,&local_1c);
          FUN_00407318(auStack_a + -6,local_1c);
          iVar6 = iVar6 + 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      if ((unaff_EBX != (int *)0x0) && (cVar2 = (**(code **)(*unaff_EBX + 0x10))(), cVar2 == '\x05')
         ) {
        iVar5 = (**(code **)(*piVar3 + 0x14))();
        (**(code **)(*piVar3 + 0xc))(piVar3,iVar5 + -1,&local_2c);
        FUN_00405b74(&local_28,local_2c);
        puVar1 = local_28;
        uVar4 = (**(code **)(*unaff_EBX + 0x94))();
        FUN_005edd58(uVar4,puVar1);
      }
      puVar1 = local_28;
      *in_FS_OFFSET = uStack_30;
      local_28 = (undefined1 *)0x654685;
      local_2c = (undefined1 *)0x65467d;
      FUN_004043ac(piVar3,uStack_30,puVar1);
      return;
    }
    FUN_00404cfc();
    puVar1 = local_1c;
  }
LAB_00654685:
  local_1c = puVar1;
  puVar1 = local_1c;
  *in_FS_OFFSET = local_24;
  local_1c = &LAB_006546da;
  local_20 = (undefined1 *)0x65469a;
  FUN_004052dc(&local_2c,local_24,puVar1);
  local_20 = (undefined1 *)0x6546a2;
  FUN_004059e8(&local_28);
  local_20 = (undefined1 *)0x6546aa;
  FUN_004052dc(&local_24);
  local_20 = (undefined1 *)0x6546b2;
  FUN_004059e8(&local_20);
  local_20 = (undefined1 *)0x6546ba;
  FUN_00407300(&local_1c);
  local_20 = (undefined1 *)0x6546c2;
  FUN_004052dc(auStack_a + -0xe);
  local_20 = (undefined1 *)0x6546ca;
  FUN_004059e8(auStack_a + -10);
  local_20 = (undefined1 *)0x6546d2;
  FUN_00407300(auStack_a + -6);
  return;
}

