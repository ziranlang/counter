import { readData, writeData } from "ziran";
import type { Element } from "ziran";
import { zx_counter_view } from "./counter.c";

export interface CounterProps {
  id: string;
  label: string;
  start?: number;
}

type ReadCount = (namespace: string, key: string, initial: number) => number;
type WriteCount = (namespace: string, key: string, value: number) => void;

const counter = zx_counter_view as (
  props: () => CounterProps,
  read: ReadCount,
  write: WriteCount
) => Element;

export function Counter(props: CounterProps): Element {
  return counter(
    () => props,
    (namespace, key, initial) => readData(namespace, key, initial),
    (namespace, key, value) => writeData(namespace, key, value)
  );
}
