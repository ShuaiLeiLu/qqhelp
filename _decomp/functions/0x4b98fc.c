// rea decompile_all
// name: FUN_004b98fc
// address: 0x4b98fc
// body: available
// range: 0x4b98fc-0x4b9a92 inclusive
// non_contiguous: false
// provider: Ghidra 12.2 (ghidra)
// analysis_profile: cd0725271a2a9827d9633995040408738e90d0edfb3e49983df18bf70a146842
// limitations: The session serves operations only after Ghidra reports default auto-analysis complete; incomplete analysis does not expose partial results.; Ghidra Program checkpoint mode is disabled: closing discards metadata edits; original executable bytes are unchanged. For stock ELF/PE/Mach-O on Linux/macOS, set REA_GHIDRA_CHECKPOINT_DIR to a private absolute directory before starting REA (restart MCP after changing its startup environment).; Cancelling an active Ghidra request terminates its ephemeral database and discards session annotations. The selected target remains open; the next provider query imports the original artifact again.; Default-space addresses use lowercase 0x-prefixed hexadecimal; other address spaces use <percent-encoded-space>:0x<hex>.; Windows Ghidra P0 accepts native x86, x86-64, ARMNT (Thumb-2) and ARM64 PE applications and DLLs, DOS MZ images, and explicitly selected raw 6502 images; managed, hostile, sensitive, and mutable-path targets are unsupported.; The Windows bridge uses authenticated IPv4 loopback because Node path-based IPC does not expose Java AF_UNIX sockets; the endpoint file contains no bearer token.; Windows sessions require the matching packaged Windows x64 native addon, local NTFS/ReFS targets and runtimes, and Windows 10 or later. Native handles enforce path admission, private DACLs, and Job Object ownership automatically.; This session uses Ghidra 12.2. The bridge is verified against 12.1.4; other 12.x (>=12.1) builds are accepted and the observed version is reported.; Pseudocode is Ghidra decompiler output, not original source and not text-equivalent to Hopper output.; External functions and functions without an analyzable body return null; other decompiler failures remain explicit.
// pseudocode: provider-specific; not original source


void FUN_004b98fc(int param_1,int param_2)

{
  char cVar1;
  undefined2 uVar2;
  undefined2 *puVar3;
  uint uVar4;
  undefined2 uVar5;
  undefined4 uVar6;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  undefined1 local_c;
  undefined1 local_b;
  
  FUN_004b9a94(param_1);
  cVar1 = *(char *)(param_2 + 9);
  if (cVar1 == '\0') {
    if (*(char *)(param_2 + 8) == '\x02') {
      uVar5 = **(undefined2 **)(param_1 + 0x70);
      uVar5 = FUN_004b934c(CONCAT22((short)((uint)*(undefined2 **)(param_1 + 0x70) >> 0x10),
                                    CONCAT11((char)uVar5,(char)((ushort)uVar5 >> 8))),0xf,3);
    }
    else if (*(char *)(param_2 + 8) == '\x10') {
      uVar5 = **(undefined2 **)(param_1 + 0x70);
      uVar5 = FUN_004b934c(CONCAT22((short)((uint)*(undefined2 **)(param_1 + 0x70) >> 0x10),
                                    CONCAT11((char)uVar5,(char)((ushort)uVar5 >> 8))),0xff,0xffff);
    }
    else {
      uVar5 = CONCAT11((char)**(undefined2 **)(param_1 + 0x70),
                       (char)((ushort)**(undefined2 **)(param_1 + 0x70) >> 8));
    }
    uVar6 = FUN_00408b74(uVar5,uVar5,uVar5);
    *(undefined4 *)(param_1 + 0x90) = uVar6;
  }
  else if (cVar1 == '\x02') {
    puVar3 = *(undefined2 **)(param_1 + 0x70);
    if (*(char *)(param_2 + 8) == '\x10') {
      uVar5 = FUN_004b934c(CONCAT22((short)((uint)puVar3 >> 0x10),
                                    CONCAT11((char)*puVar3,(char)((ushort)*puVar3 >> 8))),0xff,
                           0xffff);
      uVar2 = puVar3[1];
      local_c = FUN_004b934c(CONCAT22((short)((uint)(puVar3 + 1) >> 0x10),
                                      CONCAT11((char)uVar2,(char)((ushort)uVar2 >> 8))),
                             CONCAT22(extraout_var_01,0xff),CONCAT22(extraout_var,0xffff));
      uVar2 = puVar3[2];
      local_b = FUN_004b934c(CONCAT22((short)((uint)(puVar3 + 2) >> 0x10),
                                      CONCAT11((char)uVar2,(char)((ushort)uVar2 >> 8))),
                             CONCAT22(extraout_var_02,0xff),CONCAT22(extraout_var_00,0xffff));
    }
    else {
      uVar5 = CONCAT11((char)*puVar3,(char)((ushort)*puVar3 >> 8));
      local_c = (undefined1)((ushort)puVar3[1] >> 8);
      local_b = (undefined1)((ushort)puVar3[2] >> 8);
    }
    uVar6 = FUN_00408b74(uVar5,local_c,local_b);
    *(undefined4 *)(param_1 + 0x90) = uVar6;
  }
  else if ((cVar1 != '\x04') && (cVar1 != '\x06')) {
    FUN_00406a34(param_1 + 0x8c,PTR_DAT_004b8450,1,0x100);
    uVar6 = FUN_0043db58();
    FUN_00403188(*(undefined4 *)(param_1 + 0x70),*(undefined4 *)(param_1 + 0x8c),uVar6);
    uVar4 = *(uint *)(param_1 + 0x78);
    if (uVar4 < 0x100) {
      FUN_00403aac(*(int *)(param_1 + 0x8c) + uVar4,0x100 - uVar4,0xff);
    }
  }
  return;
}

