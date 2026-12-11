// rea decompile_all
// name: FUN_0062b060
// address: 0x62b060
// body: available
// range: 0x62b060-0x62b113 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_0062b060(void)

{
  short sVar1;
  ushort uVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  undefined4 extraout_ECX;
  char cVar6;
  undefined3 uVar7;
  undefined4 *in_stack_00000004;
  byte in_stack_00000008;
  undefined4 in_stack_0000000c;
  undefined4 *puVar8;
  
  sVar1 = FUN_0040559c(in_stack_0000000c);
  iVar3 = FUN_0040579c(in_stack_0000000c);
  pcVar4 = (char *)(iVar3 + sVar1 + -1);
  FUN_00405928(in_stack_00000004,sVar1 + 1);
  iVar3 = FUN_0040579c(*in_stack_00000004);
  pcVar5 = (char *)(iVar3 + sVar1);
  iVar3 = (uint)(ushort)(sVar1 >> 0xf) << 0x10;
  for (; uVar7 = (undefined3)((uint)iVar3 >> 8), sVar1 != 0; sVar1 = sVar1 + -1) {
    cVar6 = *pcVar4;
    pcVar4 = pcVar4 + -1;
    uVar2 = (ushort)(byte)(cVar6 - 0x30) * (ushort)in_stack_00000008 + (short)iVar3;
    iVar3 = CONCAT31(uVar7,(char)(uVar2 / 10));
    *pcVar5 = (char)(uVar2 % 10) + '0';
    pcVar5 = pcVar5 + -1;
  }
  cVar6 = (char)iVar3 + '0';
  *pcVar5 = cVar6;
  if (*(char *)*in_stack_00000004 == '0') {
    puVar8 = in_stack_00000004;
    iVar3 = FUN_0040559c(*in_stack_00000004,CONCAT31(uVar7,cVar6),extraout_ECX,in_stack_00000004);
    FUN_004057fc(*in_stack_00000004,2,iVar3 + -1,puVar8);
  }
  return;
}

